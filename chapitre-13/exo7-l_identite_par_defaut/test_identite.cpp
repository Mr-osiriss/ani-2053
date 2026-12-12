// test_identite.cpp - la vue 2D par defaut, sur un viewport plein cadre,
// doit donner l'identite : un point (x, y) retombe sur le pixel (x, y).
// On appelle le vrai NkView2D::ToProjectionMatrix du moteur.
#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"

#include <cmath>
#include <cstdio>

using nkentseu::float32;
using nkentseu::renderer::NkView2D;

struct Mesure {
	float32 ecartMax;
	long exacts;
	long total;
};

// Projette chaque point entier de [0, W] x [0, H] avec la vue donnee,
// puis l'etale sur le viewport plein cadre (0, 0, W, H), comme le dorsal logiciel.
static Mesure Mesurer(const NkView2D& vue, int largeur, int hauteur) {
	float32 m[16];
	vue.ToProjectionMatrix(m);

	const float32 vx = 0.f;
	const float32 vy = 0.f;
	const float32 vw = static_cast<float32>(largeur);
	const float32 vh = static_cast<float32>(hauteur);

	Mesure r = {0.f, 0, 0};
	for (int iy = 0; iy <= hauteur; ++iy) {
		for (int ix = 0; ix <= largeur; ++ix) {
			const float32 x = static_cast<float32>(ix);
			const float32 y = static_cast<float32>(iy);
			// Etape 1 : projection (recopiee telle quelle)
			const float32 nx = m[0] * x + m[4] * y + m[12];
			const float32 ny = m[1] * x + m[5] * y + m[13];
			// Etape 2 : viewport (recopiee telle quelle)
			const float32 px = vx + (nx + 1) * 0.5f * vw;
			const float32 py = vy + (1 - ny) * 0.5f * vh;

			const float32 ex = std::fabs(px - x);
			const float32 ey = std::fabs(py - y);
			const float32 ecart = ex > ey ? ex : ey;
			if (ecart > r.ecartMax) {
				r.ecartMax = ecart;
			}
			if (ecart == 0.f) {
				++r.exacts;
			}
			++r.total;
		}
	}
	return r;
}

static NkView2D VueParDefaut(int largeur, int hauteur) {
	NkView2D vue;
	vue.center = {largeur * 0.5f, hauteur * 0.5f};
	vue.size = {static_cast<float32>(largeur), static_cast<float32>(hauteur)};
	vue.rotation = 0.f;
	return vue;
}

int main() {
	const float32 tolerance = 0.001f; // un millieme de pixel
	const int tailles[4][2] = {{800, 600}, {1280, 720}, {1920, 1080}, {333, 217}};
	bool toutPasse = true;

	for (int i = 0; i < 4; ++i) {
		const int w = tailles[i][0];
		const int h = tailles[i][1];
		const Mesure r = Mesurer(VueParDefaut(w, h), w, h);
		const bool ok = r.ecartMax < tolerance;
		if (!ok) {
			toutPasse = false;
		}
		std::printf("identite %dx%d : ecart max %.9g pixel, %ld exacts sur %ld %s\n", w, h,
		            static_cast<double>(r.ecartMax), r.exacts, r.total, ok ? "OK" : "ECHEC");
	}

	// Temoin : une vue zoomee x2 doit s'ecarter, sinon le test ne sait pas echouer.
	NkView2D zoom;
	zoom.center = {400.f, 300.f};
	zoom.size = {400.f, 300.f};
	zoom.rotation = 0.f;
	const Mesure t = Mesurer(zoom, 800, 600);
	const bool temoinOk = t.ecartMax > 1.f;
	if (!temoinOk) {
		toutPasse = false;
	}
	std::printf("temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n",
	            static_cast<double>(t.ecartMax), temoinOk ? "OK" : "ECHEC");

	if (toutPasse) {
		std::printf("TOUS LES TESTS PASSENT\n");
		return 0;
	}
	return 1;
}
