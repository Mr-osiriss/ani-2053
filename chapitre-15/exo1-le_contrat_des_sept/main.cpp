// Lit le contrat de plusieurs chargeurs et juge chaque propriete demandee.
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <utility>
#include <vector>

using Couple = std::pair<std::string, std::string>;

static std::string Juger(const Couple& demande, const std::map<Couple, std::string>& contrat) {
	const auto trouve = contrat.find(demande);
	if (trouve == contrat.end()) {
		return "MUET";
	}
	if (trouve->second == "LU") {
		return "PORTE";
	}
	if (trouve->second == "FORMAT_NON") {
		return "PERDU_DEFINITIF";
	}
	return "PERDU_REVISABLE";
}

int main() {
	int n = 0;
	std::cin >> n;
	std::map<Couple, std::string> contrat;
	for (int i = 0; i < n; ++i) {
		Couple couple;
		std::string etat;
		std::cin >> couple.first >> couple.second >> etat;
		contrat[couple] = etat;
	}

	int m = 0;
	std::cin >> m;
	std::map<std::string, int> compte;
	std::vector<std::string> aDocumenter;
	for (int i = 0; i < m; ++i) {
		Couple demande;
		std::cin >> demande.first >> demande.second;
		const std::string verdict = Juger(demande, contrat);
		++compte[verdict];
		std::cout << demande.first << ' ' << demande.second << ' ' << verdict << '\n';

		const auto debut = aDocumenter.begin();
		const auto fin = aDocumenter.end();
		const bool nouveau = std::find(debut, fin, demande.first) == fin;
		if (verdict == "MUET" && nouveau) {
			aDocumenter.push_back(demande.first);
		}
	}

	std::cout << "PORTEES " << compte["PORTE"] << '\n';
	std::cout << "DEFINITIVES " << compte["PERDU_DEFINITIF"] << '\n';
	std::cout << "REVISABLES " << compte["PERDU_REVISABLE"] << '\n';
	std::cout << "MUETTES " << compte["MUET"] << '\n';
	std::cout << "A_DOCUMENTER";
	if (aDocumenter.empty()) {
		std::cout << " AUCUN";
	}
	for (const std::string& format : aDocumenter) {
		std::cout << ' ' << format;
	}
	std::cout << '\n';
	return 0;
}
