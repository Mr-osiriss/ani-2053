// test_autosave.cpp
// Dix tests de NkRefAutosave : aucune fenetre, aucune ecriture, aucun appel au temps reel.
// Le temps est donne a Tick par pas de 1.0f, exacts en float32.

#include "NkRefAutosave.h"

#include <cstdio>

using nkref::NkRefAutosave;
using nkentseu::NkString;
using nkentseu::float32;

static int gFailures = 0;

static void Report(int k, const char *what, bool ok) {
	std::printf("%d. %s %s\n", k, what, ok ? "OK" : "ECHEC");
	if (!ok) {
		++gFailures;
	}
}

// Avance de 'seconds' secondes par pas de 1 s ; dit si un Tick a demande une sauvegarde.
static bool Advance(NkRefAutosave &autosave, int seconds) {
	bool asked = false;
	for (int i = 0; i < seconds; ++i) {
		if (autosave.Tick(1.0f)) {
			asked = true;
		}
	}
	return asked;
}

static const float32 kInterval = 30.0f;

static bool TestNoChangeNoSave() {
	NkRefAutosave autosave(kInterval);
	return !Advance(autosave, 3600);
}

static bool TestChangeNotSavedBeforeInterval() {
	NkRefAutosave autosave(kInterval);
	autosave.Touch();
	return !Advance(autosave, 29);
}

static bool TestChangeSavedAtInterval() {
	NkRefAutosave autosave(kInterval);
	autosave.Touch();
	bool early = Advance(autosave, 29);
	bool atInterval = autosave.Tick(1.0f);
	return !early && atInterval;
}

static bool TestNothingAfterSaveWithoutChange() {
	NkRefAutosave autosave(kInterval);
	autosave.Touch();
	bool first = Advance(autosave, 30);
	autosave.Saved();
	return first && !Advance(autosave, 3600);
}

static bool TestChangeAfterLongWaitSavedAtOnce() {
	NkRefAutosave autosave(kInterval);
	Advance(autosave, 600);
	autosave.Touch();
	return autosave.Tick(1.0f);
}

static bool TestSavedCancelsPendingSave() {
	NkRefAutosave autosave(kInterval);
	autosave.Touch();
	Advance(autosave, 10);
	autosave.Saved();
	return !Advance(autosave, 3600);
}

static bool TestBackupIsNotDocument() {
	NkString document("plans/maison.nkref");
	return NkRefAutosave::BackupPath(document) != document;
}

static bool TestBackupStartsWithDocument() {
	NkString document("plans/maison.nkref");
	NkString backup = NkRefAutosave::BackupPath(document);
	return backup.StartsWith(document.CStr()) && backup.Length() > document.Length();
}

static bool TestUnnamedBoardHasBackup() {
	NkString backup = NkRefAutosave::BackupPath(NkString());
	return !backup.Empty() && backup == "planche-sans-nom.nkref.auto";
}

// Dixieme cas : un pas de temps negatif (saut arriere d'une source de temps)
// ne doit pas repousser une sauvegarde deja due.
static bool TestNegativeDtDoesNotDelaySave() {
	NkRefAutosave autosave(kInterval);
	autosave.Touch();
	bool early = Advance(autosave, 29);
	bool onNegative = autosave.Tick(-1000.0f);
	bool next = autosave.Tick(1.0f);
	return !early && !onNegative && next;
}

int main() {
	Report(1, "sans modification, aucune sauvegarde en une heure",
		TestNoChangeNoSave());
	Report(2, "une modification n'est pas sauvee avant l'intervalle",
		TestChangeNotSavedBeforeInterval());
	Report(3, "une modification est sauvee a l'intervalle",
		TestChangeSavedAtInterval());
	Report(4, "apres une sauvegarde, plus rien sans modification",
		TestNothingAfterSaveWithoutChange());
	Report(5, "apres une longue attente, une modification est sauvee tout de suite",
		TestChangeAfterLongWaitSavedAtOnce());
	Report(6, "Saved() annule une sauvegarde en attente",
		TestSavedCancelsPendingSave());
	Report(7, "le secours n'est pas le document",
		TestBackupIsNotDocument());
	Report(8, "le secours commence par le chemin du document",
		TestBackupStartsWithDocument());
	Report(9, "une planche sans nom a quand meme un secours",
		TestUnnamedBoardHasBackup());
	Report(10, "un temps negatif ne repousse pas une sauvegarde due",
		TestNegativeDtDoesNotDelaySave());
	if (gFailures != 0) {
		std::printf("%d TEST(S) EN ECHEC\n", gFailures);
		return 1;
	}
	std::printf("TOUS LES TESTS PASSENT\n");
	return 0;
}
