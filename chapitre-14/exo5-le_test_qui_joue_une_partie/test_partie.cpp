// Joue une partie complete contre les vraies regles de NkDames, sans fenetre.
#include "Dames/NkDamesRegles.h"
#include <cstdio>
#include <cstring>
using namespace nkentseu;
using namespace nkentseu::jeux;

struct Bilan { int32 coups = 0; bool ok = false; NkDamesCamp gagnant = NkDamesCamp::NK_BLANC; NkDamesPartie fin; };

static Bilan JouerPartie() {
	Bilan b;
	bool refus = false;
	while (!b.fin.EstTerminee(b.gagnant) && b.coups < 1000) {
		NkVector<NkDamesCoup> coups;
		b.fin.CoupsLegaux(coups);
		if (coups.Size() == 0 || !b.fin.Jouer(coups[0])) { refus = true; break; }
		++b.coups;
	}
	NkVector<NkDamesCoup> reste;
	b.fin.CoupsLegaux(reste);
	const bool finie = !refus && b.fin.EstTerminee(b.gagnant);
	b.ok = finie && reste.Size() == 0 && b.gagnant != b.fin.Trait();
	return b;
}

int main() {
	const Bilan a = JouerPartie();
	std::printf("partie : %d coups, blancs %d pieces, noirs %d pieces, gagnant %s %s\n", a.coups,
				a.fin.CompterPieces(NkDamesCamp::NK_BLANC), a.fin.CompterPieces(NkDamesCamp::NK_NOIR),
				a.gagnant == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR", a.ok ? "OK" : "ECHEC");
	const Bilan b = JouerPartie();
	const bool pareil = b.coups == a.coups && b.gagnant == a.gagnant && b.ok == a.ok
						&& std::memcmp(&a.fin, &b.fin, sizeof(NkDamesPartie)) == 0;
	std::printf("rejouee : %s\n", pareil ? "identique OK" : "differente ECHEC");
	if (a.ok && pareil) { std::printf("TOUS LES TESTS PASSENT\n"); }
	return (a.ok && pareil) ? 0 : 1;
}
