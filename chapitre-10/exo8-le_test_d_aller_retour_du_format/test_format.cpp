// test_format.cpp
// Test d'aller-retour du format .nkref (NkRefFile.h), sans fenetre ni rendu :
// construire une planche, l'ecrire, la relire, la reecrire, comparer les octets.

#include "NkRef/NkRefFile.h"

#include <cstdio>

using nkentseu::float32;
using nkentseu::uint8;
using nkentseu::usize;
using nkentseu::NkVector;
using nkentseu::math::NkVec2f;
using nkref::NkRefBoard;
using nkref::NkRefFileImage;
using nkref::NkRefLoadedItem;
using nkref::NkRefStroke;
using nkref::NkRefView;

// Octets source inventes : ils n'ont pas a etre de vraies images.
static const uint8 kSourceA[] = {0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A};
static const uint8 kSourceB[] = {0xFF, 0xD8, 0xFF, 0xE0, 'J', 'F', 'I', 'F', 0x00};

// Planche d'origine : deux images, un trait de crayon, une vue hors de l'origine.
static void ConstruirePlanche(NkRefBoard &board, NkRefView &view) {
	board.AddItem(NkVec2f{-120.5f, 40.25f}, 64, 48, "a.png");
	board.AddItem(NkVec2f{310.0f, -75.5f}, 32, 32, "b.jpg");
	board.items[0].scale = 1.5f;
	board.items[0].rotationDeg = 30.0f;
	board.items[0].opacity = 0.75f;
	board.items[0].mirrorX = true;
	board.items[1].scale = 0.5f;
	board.items[1].rotationDeg = -45.0f;
	board.items[1].mirrorY = true;
	board.BeginStroke(10, 200, 30, 4.5f, NkVec2f{0.0f, 0.0f});
	board.AppendStrokePoint(NkVec2f{25.0f, 12.5f}, 1.0f);
	board.AppendStrokePoint(NkVec2f{60.0f, -8.0f}, 1.0f);
	view.center = NkVec2f{250.0f, -130.0f};
	view.zoom = 1.75f;
}

// Reconstruit une planche et des octets source a partir de ce qui a ete relu.
static void Reconstruire(const NkVector<NkRefLoadedItem> &lus, const NkVector<NkRefStroke> &traits,
						 NkRefBoard &board, NkVector<NkRefFileImage> &images) {
	for (usize i = 0; i < lus.Size(); ++i) {
		board.items.PushBack(lus[i].item);
		NkRefFileImage img;
		img.data = lus[i].src.Data();
		img.size = lus[i].src.Size();
		images.PushBack(img);
	}
	for (usize s = 0; s < traits.Size(); ++s) {
		board.strokes.PushBack(traits[s]);
	}
}

static bool MemesOctets(const NkVector<uint8> &a, const NkVector<uint8> &b) {
	if (a.Size() != b.Size()) {
		return false;
	}
	for (usize i = 0; i < a.Size(); ++i) {
		if (a[i] != b[i]) {
			return false;
		}
	}
	return true;
}

int main() {
	NkRefBoard planche;
	NkRefView vue;
	ConstruirePlanche(planche, vue);
	const bool sombre = true;
	const bool grille = false;
	NkRefFileImage sources[2];
	sources[0].data = kSourceA;
	sources[0].size = sizeof(kSourceA);
	sources[1].data = kSourceB;
	sources[1].size = sizeof(kSourceB);

	// 1. Ecrire.
	NkVector<uint8> premiere;
	nkref::NkRefSerialize(premiere, planche, sources, vue, sombre, grille);

	// 2. Relire.
	NkVector<NkRefLoadedItem> itemsLus;
	NkVector<NkRefStroke> traitsLus;
	NkRefView vueLue;
	bool sombreLu = false;
	bool grilleLue = true;
	const bool relu = nkref::NkRefDeserialize(premiere.Data(), premiere.Size(), itemsLus,
											  traitsLus, vueLue, sombreLu, grilleLue);

	// 3. Reconstruire une planche avec ce qui a ete relu, et la reecrire.
	NkRefBoard plancheRelue;
	NkVector<NkRefFileImage> sourcesLues;
	Reconstruire(itemsLus, traitsLus, plancheRelue, sourcesLues);
	NkVector<uint8> seconde;
	nkref::NkRefSerialize(seconde, plancheRelue, sourcesLues.Data(), vueLue, sombreLu, grilleLue);

	// 4. Comparer les deux ecritures, octet par octet.
	const bool identiques = relu && MemesOctets(premiere, seconde);
	std::printf("octets : %u, relu : %s, identiques : %s\n", (unsigned)premiere.Size(),
				relu ? "OUI" : "NON", identiques ? "OUI" : "NON");
	return identiques ? 0 : 1;
}
