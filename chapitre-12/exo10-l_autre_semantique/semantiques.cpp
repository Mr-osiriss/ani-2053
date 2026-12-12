// semantiques.cpp
// Compare deux semantiques de l'intervalle de sauvegarde automatique :
//   - NkRefAutosave      : l'intervalle se compte depuis la derniere sauvegarde ;
//   - NkRefAutosaveModif : l'intervalle se compte depuis la derniere modification.
// Aucune fenetre, aucune ecriture, aucun appel au temps reel : le temps est donne a Tick.

#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"

#include <cstdio>

using nkref::NkRefAutosave;
using nkref::NkRefAutosaveModif;
using nkentseu::float32;

static const float32 kInterval = 60.0f;
static const int kTouchCall = 150;
static const int kLeaveCall = 170;
static const int kCalls = 3600;

// Test qui distingue : 600 Tick(1.0f) sans rien changer, puis Touch(), puis un Tick(1.0f).
// Il passe si ce dernier Tick rend vrai.
template <typename Autosave>
static bool Distinguish() {
	Autosave autosave(kInterval);
	for (int i = 0; i < 600; ++i) {
		autosave.Tick(1.0f);
	}
	autosave.Touch();
	return autosave.Tick(1.0f);
}

// Scenario « l'artiste part dejeuner » : appels Tick(1.0f) numerotes de 1 a 3600,
// Touch() juste avant l'appel 150, depart apres l'appel 170.
// Rend le numero du premier appel, 150 ou plus, qui rend vrai (0 si aucun).
template <typename Autosave>
static int Lunch() {
	Autosave autosave(kInterval);
	int backup = 0;
	for (int call = 1; call <= kCalls; ++call) {
		if (call == kTouchCall) {
			autosave.Touch();
		}
		if (autosave.Tick(1.0f)) {
			autosave.Saved();
			if (backup == 0 && call >= kTouchCall) {
				backup = call;
			}
		}
	}
	return backup;
}

static const char *Verdict(bool ok) {
	return ok ? "OK" : "ECHEC";
}

static const char *Truth(bool value) {
	return value ? "vrai" : "faux";
}

static void PrintLunch(const char *label, int backup) {
	int window = backup - kTouchCall;
	bool beforeLeaving = backup != 0 && backup <= kLeaveCall;
	std::printf("%s : touche %d, secours %d, fenetre %d, avant le depart : %s\n",
		label, kTouchCall, backup, window, beforeLeaving ? "oui" : "non");
}

int main() {
	bool save = Distinguish<NkRefAutosave>();
	bool change = Distinguish<NkRefAutosaveModif>();
	std::printf("distingue : sauvegarde %s (Tick rend %s), modification %s (Tick rend %s)\n",
		Verdict(save), Truth(save), Verdict(change), Truth(change));
	PrintLunch("depuis la sauvegarde", Lunch<NkRefAutosave>());
	PrintLunch("depuis la modification", Lunch<NkRefAutosaveModif>());
	return 0;
}
