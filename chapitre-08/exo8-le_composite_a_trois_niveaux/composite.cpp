// composite.cpp
// Un composite a trois niveaux avec le kit Canvas du 22 octobre 2026 :
//   racine (Noeud) -> milieu (Noeud, tourne) -> NkSprite texture + deux sondes.
// Chaque Noeud herite de NkTransformable et de NkDrawable, recoit ses enfants par pointeur,
// et les dessine avec l'etat compose : local.transform *= GetTransform().
//
// Sonde       : placee comme le sprite, compose l'etat recu, puis note ou son origine
//               arrive (TransformPoint de l'origine locale).
// SondeJetee  : placee au meme endroit, imite le defaut de l'ancien NkSprite : elle JETTE
//               l'etat recu et ne garde que son propre transform. Elle dessine un sprite rouge
//               a l'endroit ou ce defaut l'envoie, pour que l'image le montre aussi.
//
// Les mesures sont ecrites a cote de l'executable lance (dossier courant), dans
// composite_mesures_Debug.txt ou composite_mesures_Release.txt.
// Lancement : composite.exe [--capture=capture.png --capture-frame=10]
// Sans capture, le programme s'arrete seul par Quit() apres kImageQuit images.

#include "NKCanvas/App/NkCanvasApp.h"
#include "NKCanvas/Renderer/Core/NkDrawable.h"
#include "NKCanvas/Renderer/Core/NkRenderStates.h"
#include "NKCanvas/Renderer/Core/NkTransform.h"
#include "NKCanvas/Renderer/Core/NkTransformable.h"
#include "NKCanvas/Renderer/Resources/NkSprite.h"
#include "NKCanvas/Renderer/Resources/NkTexture.h"
#include "NKCanvas/Renderer/Targets/NkRenderTarget.h"
#include "NKWindow/Core/NkMain.h"

#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::renderer;

#if defined(NDEBUG)
static const char *kConfiguration = "Release";
#else
static const char *kConfiguration = "Debug";
#endif

static const int kImageQuit = 60;
static const int kEnfantsMax = 4;

// --- Le dessinable composite ------------------------------------------------------------------
class Noeud : public NkTransformable, public NkDrawable {
	public:
		void Ajouter(const NkDrawable *enfant) {
			if (mNombre < kEnfantsMax)
			{
				mEnfants[mNombre] = enfant;
				++mNombre;
			}
		}

		void Draw(NkRenderTarget &target, const NkRenderStates &states) const override {
			NkRenderStates local = states;
			local.transform *= GetTransform();
			for (int i = 0; i < mNombre; ++i)
			{
				target.Draw(*mEnfants[i], local);
			}
		}

	private:
		const NkDrawable *mEnfants[kEnfantsMax] = {};
		int mNombre = 0;
};

// --- Sonde qui compose l'etat recu, comme le sprite ---------------------------------------------
class Sonde : public NkTransformable, public NkDrawable {
	public:
		void Draw(NkRenderTarget &target, const NkRenderStates &states) const override {
			(void)target;
			NkRenderStates local = states;
			local.transform *= GetTransform();
			mOrigine = local.transform.TransformPoint({0.f, 0.f});
			mMesuree = true;
		}

		NkVec2f Origine() const {
			return mOrigine;
		}

		bool Mesuree() const {
			return mMesuree;
		}

	private:
		mutable NkVec2f mOrigine = {0.f, 0.f};
		mutable bool mMesuree = false;
};

// --- Sonde qui jette l'etat recu (le defaut de l'ancien NkSprite) -------------------------------
class SondeJetee : public NkTransformable, public NkDrawable {
	public:
		void Attacher(const NkSprite *temoin) {
			mTemoin = temoin;
		}

		void Draw(NkRenderTarget &target, const NkRenderStates &states) const override {
			(void)states; // le defaut : l'etat du parent est jete
			NkRenderStates local;
			local.transform *= GetTransform();
			mOrigine = local.transform.TransformPoint({0.f, 0.f});
			mMesuree = true;
			if (mTemoin != nullptr)
			{
				target.Draw(*mTemoin, local);
			}
		}

		NkVec2f Origine() const {
			return mOrigine;
		}

		bool Mesuree() const {
			return mMesuree;
		}

	private:
		const NkSprite *mTemoin = nullptr;
		mutable NkVec2f mOrigine = {0.f, 0.f};
		mutable bool mMesuree = false;
};

// --- L'application ------------------------------------------------------------------------------
class Composite : public NkCanvasApp {
	public:
		Composite() {
			Config().title = "Le composite a trois niveaux";
		}

	protected:
		bool OnInit() override {
			NkIRenderer2D *rendu = Target().GetRenderer();
			if (rendu == nullptr)
			{
				return false;
			}
			if (!mTexture.Create(*rendu, 32, 32, NkColor2D{255, 200, 0, 255}))
			{
				return false;
			}
			if (!mTextureRouge.Create(*rendu, 32, 32, NkColor2D{220, 40, 40, 255}))
			{
				return false;
			}

			// Niveau 1 : la racine, translation seule.
			mRacine.SetPosition(400.f, 200.f);
			// Niveau 2 : le milieu, translation et rotation de 90 degres.
			mMilieu.SetPosition(100.f, 50.f);
			mMilieu.SetRotation(math::NkAngle::FromDeg(90.f));
			// Niveau 3 : le sprite texture et les deux sondes, a la meme position locale.
			mSprite.SetTexture(mTexture, true);
			mSprite.SetPosition(60.f, 0.f);
			mSonde.SetPosition(60.f, 0.f);
			mSondeJetee.SetPosition(60.f, 0.f);
			mTemoinRouge.SetTexture(mTextureRouge, true);
			mSondeJetee.Attacher(&mTemoinRouge);

			mMilieu.Ajouter(&mSprite);
			mMilieu.Ajouter(&mSonde);
			mMilieu.Ajouter(&mSondeJetee);
			mRacine.Ajouter(&mMilieu);
			return true;
		}

		void OnUpdate(float32 deltaTime) override {
			(void)deltaTime;
			++mImage;
			if (mImage >= kImageQuit)
			{
				Quit();
			}
		}

		void OnRender(NkRenderWindow &target) override {
			target.Draw(mRacine);
			if (!mEcrit && mSonde.Mesuree() && mSondeJetee.Mesuree())
			{
				EcrireMesures();
				mEcrit = true;
			}
		}

	private:
		void EcrireMesures() const {
			char nom[64];
			std::snprintf(nom, sizeof(nom), "composite_mesures_%s.txt", kConfiguration);
			std::FILE *f = std::fopen(nom, "w");
			if (f == nullptr)
			{
				return;
			}
			const NkVec2f a = mSonde.Origine();
			const NkVec2f b = mSondeJetee.Origine();
			std::fprintf(f, "configuration %s, image %d\n", kConfiguration, mImage);
			std::fprintf(f, "attendu       (500.000, 310.000)\n");
			std::fprintf(f, "sonde         (%.3f, %.3f)\n", static_cast<double>(a.x),
						 static_cast<double>(a.y));
			std::fprintf(f, "sonde jetee   (%.3f, %.3f)\n", static_cast<double>(b.x),
						 static_cast<double>(b.y));
			std::fclose(f);
		}

		NkTexture mTexture;
		NkTexture mTextureRouge;
		NkSprite mSprite;
		NkSprite mTemoinRouge;
		Sonde mSonde;
		SondeJetee mSondeJetee;
		Noeud mMilieu;
		Noeud mRacine;
		int mImage = 0;
		bool mEcrit = false;
};

int nkmain(const NkEntryState &state) {
	return NkCanvasApp::Run<Composite>(state);
}
