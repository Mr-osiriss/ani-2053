// Controle un dossier de livraison : six elements attendus, aucune source.
#include <iostream>
#include <set>
#include <string>
#include <vector>

struct Fichier {
	std::string chemin;
	long long lignes = 0;
};

static std::string LireLigne() {
	std::string ligne;
	std::getline(std::cin, ligne);
	while (!ligne.empty() && (ligne.back() == '\r' || ligne.back() == ' ')) {
		ligne.pop_back();
	}
	return ligne;
}

static int LireNombre() {
	const std::string ligne = LireLigne();
	return ligne.empty() ? 0 : std::stoi(ligne);
}

static bool FinitPar(const std::string& texte, const std::string& fin) {
	return texte.size() >= fin.size()
		   && texte.compare(texte.size() - fin.size(), fin.size(), fin) == 0;
}

static std::string EnMinuscules(std::string texte) {
	for (char& c : texte) {
		if (c >= 'A' && c <= 'Z') {
			c = static_cast<char>(c - 'A' + 'a');
		}
	}
	return texte;
}

static bool EstSource(const std::string& chemin) {
	for (const char* extension : {".cpp", ".h", ".hpp", ".inl"}) {
		if (FinitPar(chemin, extension)) {
			return true;
		}
	}
	// Le "/" ajoute devant permet de reconnaitre aussi un dossier src place a la racine.
	return ("/" + chemin).find("/src/") != std::string::npos;
}

static bool EstExemple(const std::string& chemin) {
	const std::string dossier = "exemples/";
	return chemin.size() > dossier.size() && chemin.compare(0, dossier.size(), dossier) == 0
		   && chemin.back() != '/';
}

// Nombre de lignes du fichier de ce chemin exact, 0 s'il est absent.
static long long LignesDe(const std::vector<Fichier>& fichiers, const std::string& chemin) {
	for (const Fichier& f : fichiers) {
		if (f.chemin == chemin) {
			return f.lignes;
		}
	}
	return 0;
}

static std::string EtatProgramme(const std::vector<Fichier>& fichiers) {
	for (const Fichier& f : fichiers) {
		if (f.chemin.find('/') != std::string::npos || !FinitPar(f.chemin, ".exe")) {
			continue;
		}
		const bool debug = EnMinuscules(f.chemin).find("debug") != std::string::npos;
		if (f.chemin == "a.exe" || debug) {
			return "DOUTEUX " + f.chemin;
		}
		return "OK " + f.chemin;
	}
	return "MANQUE";
}

static std::string EtatModeDEmploi(long long lignes) {
	if (lignes <= 0) {
		return "MANQUE";
	}
	return lignes > 11 ? "TROP_LONG" : "OK";
}

static std::string EtatPresence(bool present) {
	return present ? "OK" : "MANQUE";
}

static void AfficherListe(const std::vector<std::string>& liste) {
	for (const std::string& element : liste) {
		std::cout << ' ' << element;
	}
	std::cout << '\n';
}

int main() {
	const int n = LireNombre();
	std::vector<Fichier> fichiers;
	std::set<std::string> chemins;
	std::vector<std::string> sources;
	bool exemple = false;
	for (int i = 0; i < n; ++i) {
		const std::string ligne = LireLigne();
		const std::size_t coupe = ligne.rfind(' ');
		if (coupe == std::string::npos) {
			continue;
		}
		Fichier f;
		f.chemin = ligne.substr(0, coupe);
		f.lignes = std::stoll(ligne.substr(coupe + 1));
		fichiers.push_back(f);
		chemins.insert(f.chemin);
		if (EstSource(f.chemin)) {
			sources.push_back(f.chemin);
		}
		if (EstExemple(f.chemin)) {
			exemple = true;
		}
	}

	const int m = LireNombre();
	std::vector<std::string> absents;
	for (int i = 0; i < m; ++i) {
		const std::string besoin = LireLigne();
		if (chemins.count(besoin) == 0) {
			absents.push_back(besoin);
		}
	}

	const std::string programme = EtatProgramme(fichiers);
	const std::string etatExemple = EtatPresence(exemple);
	const std::string mode = EtatModeDEmploi(LignesDe(fichiers, "LISEZMOI.txt"));
	const std::string manques = EtatPresence(LignesDe(fichiers, "MANQUES.txt") > 0);
	const std::string contact = EtatPresence(LignesDe(fichiers, "CONTACT.txt") > 0);

	std::cout << "PROGRAMME " << programme << '\n';
	std::cout << "BESOINS " << EtatPresence(absents.empty());
	AfficherListe(absents);
	std::cout << "EXEMPLE " << etatExemple << '\n';
	std::cout << "MODE_D_EMPLOI " << mode << '\n';
	std::cout << "MANQUES " << manques << '\n';
	std::cout << "CONTACT " << contact << '\n';
	std::cout << "SOURCES " << sources.size() << '\n';
	std::cout << "A_RETIRER" << (sources.empty() ? " AUCUN" : "");
	AfficherListe(sources);

	const bool textes = mode == "OK" && manques == "OK" && contact == "OK";
	const bool programmeOk = programme.compare(0, 3, "OK ") == 0;
	const bool livrable = programmeOk && absents.empty() && exemple && textes && sources.empty();
	std::cout << "VERDICT " << (livrable ? "LIVRABLE" : "A_REPRENDRE") << '\n';
	return 0;
}
