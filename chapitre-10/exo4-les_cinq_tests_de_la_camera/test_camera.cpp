// test_camera.cpp
// Cinq tests de la vraie camera de NkRef (NkRefView.h) : aucune fenetre, aucun rendu.
// Les nombres a virgule se comparent a une tolerance pres, jamais par ==.

#include "NkRef/NkRefView.h"

#include <cmath>
#include <cstdio>

using nkref::NkRefView;
using nkentseu::float32;
using nkentseu::math::NkVec2f;

static const float32 kTolerance = 0.001f;

static bool Proche(float32 a, float32 b) {
	return std::fabs(a - b) <= kTolerance;
}

static bool ProcheVec(const NkVec2f &a, const NkVec2f &b) {
	return Proche(a.x, b.x) && Proche(a.y, b.y);
}

static const NkVec2f kViewport{800.0f, 600.0f};

// Des pixels choisis loin du centre du viewport (400, 300), pour que chaque terme compte.
static const NkVec2f kPixels[] = {
	{0.0f, 0.0f}, {123.0f, 456.0f}, {799.0f, 1.0f}, {650.5f, 80.25f}, {37.0f, 590.0f}};
static const int kNbPixels = 5;

// aller_retour : WorldToPixel(PixelToWorld(p)) redonne p a 0,001 pres.
static bool aller_retour() {
	NkRefView vue;
	vue.center = {3.5f, -2.0f};
	vue.zoom = 2.5f;
	for (int i = 0; i < kNbPixels; ++i) {
		const NkVec2f monde = vue.PixelToWorld(kPixels[i], kViewport);
		const NkVec2f retour = vue.WorldToPixel(monde, kViewport);
		if (!ProcheVec(retour, kPixels[i])) {
			return false;
		}
	}
	return true;
}

// point_fixe : apres ZoomAtPixel(f, p, vp), PixelToWorld(p) donne le meme point du monde.
static bool point_fixe() {
	const float32 facteurs[] = {1.5f, 0.5f, 3.0f, 0.8f};
	for (int i = 0; i < kNbPixels; ++i) {
		NkRefView vue;
		vue.center = {10.0f, 5.0f};
		vue.zoom = 1.25f;
		for (int k = 0; k < 4; ++k) {
			const NkVec2f avant = vue.PixelToWorld(kPixels[i], kViewport);
			vue.ZoomAtPixel(facteurs[k], kPixels[i], kViewport);
			const NkVec2f apres = vue.PixelToWorld(kPixels[i], kViewport);
			if (!ProcheVec(avant, apres)) {
				return false;
			}
		}
	}
	return true;
}

static bool ZoomDansLesBornes(const NkRefView &vue) {
	return vue.zoom >= NkRefView::kZoomMin && vue.zoom <= NkRefView::kZoomMax;
}

// bornes : un zoom de facteur 1000 puis un de facteur 0,00001 restent entre kZoomMin et kZoomMax.
static bool bornes() {
	NkRefView vue;
	vue.ZoomAtPixel(1000.0f, kPixels[1], kViewport);
	if (!ZoomDansLesBornes(vue)) {
		return false;
	}
	vue.ZoomAtPixel(0.00001f, kPixels[1], kViewport);
	return ZoomDansLesBornes(vue);
}

// grille : quand le zoom diminue, GridSpacing(m) ne diminue jamais.
static bool grille() {
	const float32 minimums[] = {8.0f, 24.0f, 100.0f};
	for (int k = 0; k < 3; ++k) {
		NkRefView vue;
		vue.zoom = NkRefView::kZoomMax;
		float32 precedent = vue.GridSpacing(minimums[k]);
		while (vue.zoom > NkRefView::kZoomMin) {
			vue.ZoomAtPixel(0.9f, kPixels[3], kViewport);
			const float32 espacement = vue.GridSpacing(minimums[k]);
			if (espacement < precedent - kTolerance) {
				return false;
			}
			precedent = espacement;
		}
	}
	return true;
}

// origine : apres un zoom, un deplacement et Reset(), centre (0, 0) et zoom 1.
static bool origine() {
	NkRefView vue;
	vue.ZoomAtPixel(4.0f, kPixels[1], kViewport);
	vue.PanByPixels(250.0f, -130.0f);
	vue.Reset();
	return ProcheVec(vue.center, NkVec2f{0.0f, 0.0f}) && Proche(vue.zoom, 1.0f);
}

static void Afficher(const char *nom, bool ok) {
	std::printf("TEST %s : %s\n", nom, ok ? "OK" : "ECHEC");
}

int main() {
	Afficher("aller_retour", aller_retour());
	Afficher("point_fixe", point_fixe());
	Afficher("bornes", bornes());
	Afficher("grille", grille());
	Afficher("origine", origine());
	return 0;
}
