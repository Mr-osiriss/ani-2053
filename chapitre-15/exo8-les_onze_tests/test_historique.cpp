// test_historique.cpp
// Onze tests de NkRefHistorique contre le vrai modele de la planche (NkRefBoard).
// Chaque test construit sa planche et son historique : aucun ne depend d'un autre.

#include "NkRefHistorique.h"

#include <cstdio>

using nkentseu::int32;
using nkentseu::NkString;
using nkentseu::NkVector;
using nkentseu::uint32;
using nkentseu::usize;
using nkentseu::math::NkVec2f;
using nkref::NkRefBoard;
using nkref::NkRefHistorique;
using nkref::NkRefItem;

static int gEchecs = 0;

static void Rapport(int k, const char *quoi, bool ok) {
	std::printf("%d. %s %s\n", k, quoi, ok ? "OK" : "ECHEC");
	if (!ok) {
		++gEchecs;
	}
}

// Egalite exacte de deux images, champ par champ, sans tolerance.
static bool MemeImage(const NkRefItem &a, const NkRefItem &b) {
	return a.id == b.id
		&& a.pos.x == b.pos.x
		&& a.pos.y == b.pos.y
		&& a.scale == b.scale
		&& a.rotationDeg == b.rotationDeg
		&& a.opacity == b.opacity
		&& a.mirrorX == b.mirrorX
		&& a.mirrorY == b.mirrorY
		&& a.texW == b.texW
		&& a.texH == b.texH
		&& a.selected == b.selected
		&& a.sourcePath == b.sourcePath;
}

// Egalite exacte de ce que l'historique promet de rendre : items (ordre compris) et active.
static bool MemeEtat(const NkRefBoard &a, const NkRefBoard &b) {
	if (a.active != b.active || a.items.Size() != b.items.Size()) {
		return false;
	}
	for (usize i = 0; i < a.items.Size(); ++i) {
		if (!MemeImage(a.items[i], b.items[i])) {
			return false;
		}
	}
	return true;
}

// Trois images d'identifiants 1, 2 et 3 ; celle du milieu est selectionnee et active.
static NkRefBoard PlancheDeTrois() {
	NkRefBoard planche;
	planche.AddItem({0.1f, 0.2f}, 640, 480, NkString("refs/arbre.png"));
	planche.AddItem({700.3f, 0.7f}, 800, 600, NkString("refs/maison.png"));
	planche.AddItem({0.9f, 650.1f}, 320, 200, NkString());
	planche.Select(1, false);
	return planche;
}

static void Supprimer(NkRefBoard &planche, NkRefHistorique &historique) {
	NkVector<int32> retires;
	historique.Avant(planche, 0);
	planche.RemoveSelected(retires);
}

// Un glisser : Avant est appele a chaque pas, comme le ferait un mouvement de souris.
static void Glisser(NkRefBoard &planche, NkRefHistorique &historique, uint32 geste, int pas,
					const NkVec2f &delta) {
	for (int i = 0; i < pas; ++i) {
		historique.Avant(planche, geste);
		planche.MoveSelected(delta);
	}
	historique.FinDuGeste();
}

static bool TestRienAuDepart() {
	NkRefBoard planche = PlancheDeTrois();
	const NkRefBoard depart = planche;
	NkRefHistorique historique;
	const bool annule = historique.Annuler(planche);
	const bool refait = historique.Refaire(planche);
	return !historique.PeutAnnuler() && !historique.PeutRefaire() && !annule && !refait
		&& MemeEtat(planche, depart);
}

static bool TestSuppression() {
	NkRefBoard planche = PlancheDeTrois();
	NkRefHistorique historique;
	Supprimer(planche, historique);
	return planche.items.Size() == 2 && planche.items[0].id == 1 && planche.items[1].id == 3
		&& planche.active == -1 && historique.PeutAnnuler();
}

static bool TestSuppressionAnnulee() {
	NkRefBoard planche = PlancheDeTrois();
	const NkRefBoard depart = planche;
	NkRefHistorique historique;
	Supprimer(planche, historique);
	const bool change = !MemeEtat(planche, depart);
	const bool annule = historique.Annuler(planche);
	return change && annule && MemeEtat(planche, depart) && !historique.PeutAnnuler();
}

static bool TestSuppressionRefaite() {
	NkRefBoard planche = PlancheDeTrois();
	NkRefHistorique historique;
	Supprimer(planche, historique);
	const NkRefBoard apres = planche;
	const bool annule = historique.Annuler(planche);
	const bool revenue = planche.items.Size() == 3;
	const bool refait = historique.Refaire(planche);
	return annule && revenue && refait && MemeEtat(planche, apres) && !historique.PeutRefaire();
}

static bool TestFuturApresAnnulation() {
	NkRefBoard planche = PlancheDeTrois();
	NkRefHistorique historique;
	Supprimer(planche, historique);
	const bool avant = historique.PeutRefaire();
	historique.Annuler(planche);
	return !avant && historique.PeutRefaire();
}

static bool TestActionNouvelleEffaceLeFutur() {
	NkRefBoard planche = PlancheDeTrois();
	NkRefHistorique historique;
	Supprimer(planche, historique);
	historique.Annuler(planche);
	const bool futur = historique.PeutRefaire();
	historique.Avant(planche, 0);
	planche.MoveSelected({5.0f, 0.0f});
	const NkRefBoard deplacee = planche;
	const bool refait = historique.Refaire(planche);
	return futur && !historique.PeutRefaire() && !refait && MemeEtat(planche, deplacee);
}

static bool TestGlisserEnUneAnnulation() {
	NkRefBoard planche = PlancheDeTrois();
	NkRefHistorique historique;
	Glisser(planche, historique, 7, 100, {1.0f, 0.0f});
	int annulations = 0;
	while (historique.Annuler(planche)) {
		++annulations;
	}
	return annulations == 1;
}

// 0.1 et 0.3 ne sont pas exacts en float32 : refaire le chemin a l'envers laisserait
// un ecart, seul l'instantane rend la position au bit pres.
static bool TestPositionDeDepartRendue() {
	NkRefBoard planche = PlancheDeTrois();
	const NkVec2f depart = planche.items[1].pos;
	NkRefHistorique historique;
	Glisser(planche, historique, 7, 100, {0.1f, -0.3f});
	const NkVec2f arrivee = planche.items[1].pos;
	const bool bouge = arrivee.x > depart.x + 9.0f && arrivee.y < depart.y - 29.0f;
	historique.Annuler(planche);
	const NkVec2f rendue = planche.items[1].pos;
	return bouge && rendue.x == depart.x && rendue.y == depart.y;
}

static bool TestDeuxGestesDeuxAnnulations() {
	NkRefBoard planche = PlancheDeTrois();
	const NkRefBoard depart = planche;
	NkRefHistorique historique;
	Glisser(planche, historique, 1, 100, {1.0f, 0.0f});
	const NkRefBoard milieu = planche;
	Glisser(planche, historique, 2, 100, {0.0f, 1.0f});
	const bool premiere = historique.Annuler(planche) && MemeEtat(planche, milieu);
	const bool seconde = historique.Annuler(planche) && MemeEtat(planche, depart);
	return premiere && seconde && !MemeEtat(milieu, depart) && !historique.PeutAnnuler();
}

// Soixante actions, profondeur 50 par defaut : cinquante annulations, puis plus rien,
// et l'on s'arrete a l'etat qui suivait la dixieme action, pas au depart.
static bool TestPileBornee() {
	NkRefBoard planche = PlancheDeTrois();
	NkRefBoard dixieme;
	NkRefHistorique historique;
	for (int i = 0; i < 60; ++i) {
		if (i == 10) {
			dixieme = planche;
		}
		historique.Avant(planche, 0);
		planche.MoveSelected({1.0f, 0.0f});
	}
	int annulations = 0;
	while (historique.Annuler(planche)) {
		++annulations;
	}
	return annulations == 50 && MemeEtat(planche, dixieme);
}

// Cinq actions de natures differentes ; on descend toute la pile puis on la remonte,
// en comparant chaque etat traverse a celui qu'on avait note.
static bool TestAllerRetourExact() {
	NkRefBoard planche = PlancheDeTrois();
	NkRefHistorique historique;
	NkVector<NkRefBoard> etats;
	etats.PushBack(planche);

	historique.Avant(planche, 0);
	planche.items[1].rotationDeg = 33.3f;
	planche.items[1].scale = 0.7f;
	planche.items[1].opacity = 0.4f;
	etats.PushBack(planche);

	historique.Avant(planche, 0);
	planche.MirrorSelected(true);
	etats.PushBack(planche);

	historique.Avant(planche, 0);
	planche.RaiseActive(true);
	etats.PushBack(planche);

	historique.Avant(planche, 0);
	planche.AddItem({12.5f, -3.1f}, 64, 32, NkString("refs/ajout.png"));
	planche.Select(3, true);
	etats.PushBack(planche);

	Supprimer(planche, historique);
	etats.PushBack(planche);

	bool ok = true;
	for (usize i = etats.Size() - 1; i > 0; --i) {
		ok = ok && !MemeEtat(etats[i], etats[i - 1]);
		ok = ok && historique.Annuler(planche);
		ok = ok && MemeEtat(planche, etats[i - 1]);
	}
	ok = ok && !historique.PeutAnnuler();
	for (usize i = 1; i < etats.Size(); ++i) {
		ok = ok && historique.Refaire(planche);
		ok = ok && MemeEtat(planche, etats[i]);
	}
	return ok && !historique.PeutRefaire();
}

int main() {
	Rapport(1, "au depart, rien a annuler ni a refaire", TestRienAuDepart());
	Rapport(2, "une suppression retire l'image et devient annulable", TestSuppression());
	Rapport(3, "annuler la suppression rend l'image", TestSuppressionAnnulee());
	Rapport(4, "refaire supprime de nouveau l'image", TestSuppressionRefaite());
	Rapport(5, "un futur existe apres une annulation", TestFuturApresAnnulation());
	Rapport(6, "une action nouvelle efface le futur", TestActionNouvelleEffaceLeFutur());
	Rapport(7, "un glisser de cent pas tient en une annulation", TestGlisserEnUneAnnulation());
	Rapport(8, "annuler le glisser rend la position de depart", TestPositionDeDepartRendue());
	Rapport(9, "deux gestes demandent deux annulations", TestDeuxGestesDeuxAnnulations());
	Rapport(10, "la pile est bornee et oublie le plus vieux", TestPileBornee());
	Rapport(11, "annuler puis refaire redonne exactement l'etat", TestAllerRetourExact());
	if (gEchecs != 0) {
		std::printf("%d TEST(S) EN ECHEC\n", gEchecs);
		return 1;
	}
	std::printf("TOUS LES TESTS PASSENT\n");
	return 0;
}
