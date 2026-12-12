// mesure.cpp
// Coute de l'enregistrement et de la relecture d'une planche NkRef de N images.
// Aucune fenetre : seul le vrai format (NkRefFile.h) et le chrono du moteur (NkChrono.h).

#include "NkRef/NkRefFile.h"
#include "NKTime/NkChrono.h"

#include <cstdio>
#include <cstdlib>

using nkentseu::NkChrono;
using nkentseu::NkString;
using nkentseu::NkVector;
using nkentseu::float32;
using nkentseu::float64;
using nkentseu::uint8;
using nkentseu::uint32;
using nkentseu::usize;
using nkentseu::math::NkVec2f;

static const int kRepetitions = 20;
static const usize kSourceSize = 1000;

int main(int argc, char **argv) {
	if (argc < 2) {
		std::printf("usage : mesure N\n");
		return 1;
	}
	const int n = std::atoi(argv[1]);
	if (n <= 0) {
		std::printf("N doit etre un entier positif\n");
		return 1;
	}

	// Les memes 1000 octets source, inventes, pour chaque image.
	NkVector<uint8> source;
	source.Resize(kSourceSize);
	for (usize i = 0; i < kSourceSize; ++i) {
		source[i] = (uint8)((i * 37u + 11u) & 0xFFu);
	}

	// N images de 100 x 80, en rangees de 10, sans aucun trait.
	nkref::NkRefBoard board;
	NkVector<nkref::NkRefFileImage> images;
	for (int i = 0; i < n; ++i) {
		const NkVec2f pos{(float32)((i % 10) * 110), (float32)((i / 10) * 90)};
		board.AddItem(pos, 100u, 80u, NkString());
		nkref::NkRefFileImage im;
		im.data = source.Data();
		im.size = source.Size();
		images.PushBack(im);
	}
	const nkref::NkRefView view;

	// Ecriture : 20 appels chronometres.
	NkVector<uint8> out;
	NkChrono chronoWrite;
	for (int k = 0; k < kRepetitions; ++k) {
		nkref::NkRefSerialize(out, board, images.Data(), view, true, true);
	}
	const float64 writeMs = chronoWrite.Elapsed().ToMilliseconds() / kRepetitions;

	// Relecture : 20 appels chronometres sur les octets ecrits.
	NkVector<nkref::NkRefLoadedItem> items;
	NkVector<nkref::NkRefStroke> strokes;
	nkref::NkRefView loadedView;
	bool dark = false;
	bool grid = false;
	bool allOk = true;
	NkChrono chronoRead;
	for (int k = 0; k < kRepetitions; ++k) {
		const bool ok = nkref::NkRefDeserialize(out.Data(), out.Size(), items, strokes, loadedView,
												 dark, grid);
		if (!ok) {
			allOk = false;
		}
	}
	const float64 readMs = chronoRead.Elapsed().ToMilliseconds() / kRepetitions;

	if (!allOk || items.Size() != (usize)n) {
		std::printf("ECHEC : la relecture ne rend pas les %d images\n", n);
		return 1;
	}
	std::printf("images : %d, octets : %u, ecrire : %.3f ms, relire : %.3f ms\n", n,
				(unsigned)out.Size(), writeMs, readMs);
	return 0;
}
