// Banc du chapitre 08, exo 6 : une fonction de saut qui lit le singleton NkInput,
// la meme regle reecrite pour recevoir ses entrees, et un banc lance dans OnCommandLine,
// avant toute fenetre. Le code de sortie est le nombre d'echecs.
//
// Lancer sans argument : le banc tourne, ecrit banc_resultats.txt et s'arrete.
// Lancer avec --fenetre : pas de banc ; une fenetre s'ouvre et la version directe
// est appelee a chaque image (appuyer sur Espace, la fenetre ayant le focus).

#include "NKCanvas/App/NkCanvasApp.h"
#include "NKEvent/NkEventDispatcher.h"
#include "NKWindow/NKMain.h"

#include <cstdio>

using namespace nkentseu;
using namespace nkentseu::renderer;

static const char *const kFichierResultats = "banc_resultats.txt";
static const float32 kImpulsion = 8.0f;

struct Personnage {
	float32 vitesseY = 0.0f;
	bool auSol = true;
};

// --- Version directe : la regle et la lecture du clavier sont melees ----------------------
static void SauterDirect(Personnage &perso)
{
	if (perso.auSol && NkInput.IsKeyDown(NkKey::NK_SPACE))
	{
		perso.vitesseY = kImpulsion;
		perso.auSol = false;
	}
}

// --- Version testable : la regle recoit ce qu'elle lisait ---------------------------------
static bool DoitSauter(bool auSol, bool espaceEnfoncee)
{
	return auSol && espaceEnfoncee;
}

static void Sauter(Personnage &perso, bool espaceEnfoncee)
{
	if (DoitSauter(perso.auSol, espaceEnfoncee))
	{
		perso.vitesseY = kImpulsion;
		perso.auSol = false;
	}
}

// --- Le banc --------------------------------------------------------------------------------
struct CasDeSaut {
	const char *nom;
	bool auSol;
	bool espaceEnfoncee;
	bool doitSauter;
};

static const char *OuiNon(bool valeur)
{
	return valeur ? "oui" : "non";
}

static void Ecrire(std::FILE *sortie, const char *ligne)
{
	std::printf("%s\n", ligne);
	if (sortie != nullptr)
	{
		std::fprintf(sortie, "%s\n", ligne);
	}
}

static bool Verifier(std::FILE *sortie, int numero, const CasDeSaut &cas)
{
	Personnage perso;
	perso.auSol = cas.auSol;
	Sauter(perso, cas.espaceEnfoncee);
	const bool aSaute = perso.vitesseY > 0.0f;
	const bool attendu = cas.doitSauter;
	const bool solAttendu = attendu ? false : cas.auSol;
	const bool regleOk = DoitSauter(cas.auSol, cas.espaceEnfoncee) == attendu;
	const bool ok = regleOk && aSaute == attendu && perso.auSol == solAttendu;
	char ligne[200];
	std::snprintf(ligne, sizeof(ligne), "cas %d : %s -> saute : %s (attendu %s) : %s", numero,
				  cas.nom, OuiNon(aSaute), OuiNon(attendu), ok ? "OK" : "ECHEC");
	Ecrire(sortie, ligne);
	return ok;
}

static void EssayerDirect(std::FILE *sortie)
{
	Personnage perso;
	const bool vu = NkInput.IsKeyDown(NkKey::NK_SPACE);
	SauterDirect(perso);
	const bool aSaute = perso.vitesseY > 0.0f;
	char ligne[200];
	std::snprintf(ligne, sizeof(ligne),
				  "direct : au sol, espace voulue enfoncee -> NkInput.IsKeyDown(NK_SPACE) = %s, "
				  "saute : %s",
				  vu ? "true" : "false", OuiNon(aSaute));
	Ecrire(sortie, ligne);
}

static int LancerBanc()
{
	static const CasDeSaut kCas[] = {
		{"au sol, espace enfoncee", true, true, true},
		{"au sol, espace relachee", true, false, false},
		{"en l'air, espace enfoncee", false, true, false},
		{"en l'air, espace relachee", false, false, false},
	};
	std::FILE *sortie = std::fopen(kFichierResultats, "w");
	int echecs = 0;
	int numero = 1;
	for (const CasDeSaut &cas : kCas)
	{
		if (!Verifier(sortie, numero, cas))
		{
			++echecs;
		}
		++numero;
	}
	EssayerDirect(sortie);
	char ligne[200];
	std::snprintf(ligne, sizeof(ligne), "echecs : %d (code de sortie)", echecs);
	Ecrire(sortie, ligne);
	if (sortie != nullptr)
	{
		std::fclose(sortie);
	}
	return echecs;
}

class Banc : public NkCanvasApp {
	protected:
		NkOptional<int> OnCommandLine(const NkVector<NkString> &args) override
		{
			for (usize i = 0; i < args.Size(); ++i)
			{
				if (args[i] == "--fenetre")
				{
					return NkOptional<int>();
				}
			}
			return NkOptional<int>(LancerBanc());
		}

		void OnUpdate(float32 deltaTime) override
		{
			(void)deltaTime;
			Personnage perso;
			SauterDirect(perso);
			if (perso.vitesseY > 0.0f)
			{
				std::FILE *sortie = std::fopen(kFichierResultats, "a");
				char ligne[200];
				std::snprintf(ligne, sizeof(ligne),
							  "fenetre : espace vue par NkInput apres %.2f s, saute : oui", Time());
				Ecrire(sortie, ligne);
				if (sortie != nullptr)
				{
					std::fclose(sortie);
				}
				Quit();
			}
		}
};

int nkmain(const NkEntryState &state)
{
	return NkCanvasApp::Run<Banc>(state);
}
