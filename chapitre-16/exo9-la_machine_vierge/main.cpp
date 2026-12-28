// Rejoue l'installation d'un outil sur une machine vierge, un manque a la fois.
#include <algorithm>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

struct Besoin {
	std::string nom;
	std::string moment;
};

// Premier besoin absent du dossier dans l'ordre des moments, ou nullptr si l'essai passe.
static const Besoin* ChercherManque(const std::vector<std::string>& moments,
									const std::vector<Besoin>& besoins,
									const std::set<std::string>& dossier) {
	for (const std::string& moment : moments) {
		for (const Besoin& besoin : besoins) {
			if (besoin.moment == moment && dossier.count(besoin.nom) == 0) {
				return &besoin;
			}
		}
	}
	return nullptr;
}

int main() {
	std::vector<Besoin> besoins;
	std::set<std::string> livres;
	std::vector<std::string> moments;
	moments.push_back("LANCEMENT");

	std::string ligne;
	while (std::getline(std::cin, ligne)) {
		std::istringstream flux(ligne);
		std::string forme;
		flux >> forme;
		if (forme == "BESOIN") {
			Besoin besoin;
			flux >> besoin.nom >> besoin.moment;
			besoins.push_back(besoin);
		} else if (forme == "LIVRE") {
			std::string nom;
			flux >> nom;
			livres.insert(nom);
		} else if (forme == "SEANCE") {
			std::string action;
			while (flux >> action) {
				moments.push_back(action);
			}
		}
	}

	std::set<std::string> dossier = livres;
	int essais = 1;
	const Besoin* manque = ChercherManque(moments, besoins, dossier);
	while (manque != nullptr) {
		std::cout << "ESSAI " << essais << ' ' << manque->moment;
		std::cout << " MANQUE " << manque->nom << '\n';
		dossier.insert(manque->nom);
		++essais;
		manque = ChercherManque(moments, besoins, dossier);
	}
	std::cout << "ESSAI " << essais << " OK\n";

	// Un risque : un moment jamais essaye, et un fichier absent de la livraison d'origine.
	std::vector<std::string> risques;
	for (const Besoin& besoin : besoins) {
		const bool essaye =
			std::find(moments.begin(), moments.end(), besoin.moment) != moments.end();
		const bool note = std::find(risques.begin(), risques.end(), besoin.nom) != risques.end();
		if (!essaye && !note && livres.count(besoin.nom) == 0) {
			risques.push_back(besoin.nom);
		}
	}

	std::cout << "ESSAIS " << essais << '\n';
	std::cout << "AJOUTES " << essais - 1 << '\n';
	std::cout << "RISQUES";
	if (risques.empty()) {
		std::cout << " AUCUN";
	}
	for (const std::string& nom : risques) {
		std::cout << ' ' << nom;
	}
	std::cout << '\n';
	return 0;
}
