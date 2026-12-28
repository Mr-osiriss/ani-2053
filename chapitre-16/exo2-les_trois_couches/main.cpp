// Verifie la separation en trois couches : modele, edition, metier.
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Ligne {
	std::string forme;
	std::string a;
	std::string b;
};

static std::string Juger(const Ligne& ligne, const std::map<std::string, int>& couches) {
	const auto a = couches.find(ligne.a);
	if (a == couches.end()) {
		return "INCONNU";
	}
	if (ligne.forme == "TESTE") {
		return a->second < 3 ? "GARDE_FOU" : "OK";
	}
	const auto b = couches.find(ligne.b);
	if (b == couches.end()) {
		return "INCONNU";
	}
	return a->second < b->second ? "MONTEE" : "OK";
}

int main() {
	std::map<std::string, int> couches;
	std::vector<Ligne> lignes;
	int parCouche[4] = {0, 0, 0, 0};

	// Toute l'entree est lue avant de juger : une declaration peut venir apres son emploi.
	std::string forme;
	while (std::cin >> forme) {
		if (forme == "COMPOSANT") {
			std::string nom;
			int couche = 0;
			std::cin >> nom >> couche;
			couches[nom] = couche;
			if (couche >= 1 && couche <= 3) {
				++parCouche[couche];
			}
		} else {
			Ligne ligne;
			ligne.forme = forme;
			std::cin >> ligne.a >> ligne.b;
			lignes.push_back(ligne);
		}
	}

	std::map<std::string, int> verdicts;
	std::vector<std::string> aRevoir;
	for (const Ligne& ligne : lignes) {
		const std::string verdict = Juger(ligne, couches);
		++verdicts[verdict];
		std::cout << ligne.forme << ' ' << ligne.a << ' ' << ligne.b << ' ' << verdict << '\n';
		const bool faute = verdict == "MONTEE" || verdict == "GARDE_FOU";
		const bool nouveau = std::find(aRevoir.begin(), aRevoir.end(), ligne.a) == aRevoir.end();
		if (faute && nouveau) {
			aRevoir.push_back(ligne.a);
		}
	}

	for (int couche = 1; couche <= 3; ++couche) {
		std::cout << "COUCHE" << couche << ' ' << parCouche[couche] << '\n';
	}
	std::cout << "MONTEES " << verdicts["MONTEE"] << '\n';
	std::cout << "GARDE_FOU " << verdicts["GARDE_FOU"] << '\n';
	std::cout << "INCONNUS " << verdicts["INCONNU"] << '\n';
	std::cout << "A_REVOIR";
	if (aRevoir.empty()) {
		std::cout << " AUCUN";
	}
	for (const std::string& nom : aRevoir) {
		std::cout << ' ' << nom;
	}
	std::cout << '\n';
	return 0;
}
