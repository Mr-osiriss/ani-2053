// Depouille les notes d'une seance d'observation et range les corrections.
#include <algorithm>
#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Correction {
	std::string nom;
	int valeur = 0;
	long long cout = 0;
};

static bool PasseAvant(const Correction& a, const Correction& b) {
	if (a.valeur != b.valeur) {
		return a.valeur > b.valeur;
	}
	return a.cout < b.cout;
}

static void AfficherNoms(const std::string& etiquette, const std::vector<std::string>& noms) {
	std::cout << etiquette;
	if (noms.empty()) {
		std::cout << " AUCUN";
	}
	for (const std::string& nom : noms) {
		std::cout << ' ' << nom;
	}
	std::cout << '\n';
}

int main() {
	int notes = 0;
	std::map<std::string, int> compteurs;
	std::string premiereAnnulation = "AUCUNE";
	std::vector<std::string> abandons;
	std::vector<Correction> corrections;
	std::map<std::string, std::size_t> places;

	std::string heure;
	std::string genre;
	long long secondes = 0;
	Correction lue;
	while (std::cin >> heure >> genre >> secondes >> lue.valeur >> lue.cout >> lue.nom) {
		if (genre == "HESITATION" && secondes < 3) {
			continue;
		}
		++notes;
		++compteurs[genre];
		if (genre == "ANNULATION" && compteurs[genre] == 1) {
			premiereAnnulation = heure;
		}
		if (genre == "ABANDON") {
			abandons.push_back(lue.nom);
		}
		const auto place = places.find(lue.nom);
		if (place == places.end()) {
			places[lue.nom] = corrections.size();
			corrections.push_back(lue);
		} else {
			Correction& connue = corrections[place->second];
			connue.valeur = std::max(connue.valeur, lue.valeur);
		}
	}

	std::vector<std::string> jourMeme;
	std::vector<Correction> autres;
	for (const Correction& correction : corrections) {
		if (correction.cout <= 5) {
			jourMeme.push_back(correction.nom);
		} else {
			autres.push_back(correction);
		}
	}
	// Le tri stable garde l'ordre des places a valeur et cout egaux.
	std::stable_sort(autres.begin(), autres.end(), PasseAvant);
	std::vector<std::string> ensuite;
	for (const Correction& correction : autres) {
		ensuite.push_back(correction.nom);
	}

	std::cout << "NOTES " << notes << '\n';
	std::cout << "HESITATIONS " << compteurs["HESITATION"] << '\n';
	std::cout << "QUESTIONS " << compteurs["QUESTION"] << '\n';
	std::cout << "CONTOURNEMENTS " << compteurs["CONTOURNEMENT"] << '\n';
	std::cout << "NON_ESSAYES " << compteurs["NON_ESSAYE"] << '\n';
	std::cout << "ABANDONS " << compteurs["ABANDON"] << '\n';
	std::cout << "ANNULATIONS " << compteurs["ANNULATION"] << '\n';
	std::cout << "PREMIERE_ANNULATION " << premiereAnnulation << '\n';
	AfficherNoms("LE_PLUS_GRAVE", abandons);
	AfficherNoms("JOUR_MEME", jourMeme);
	AfficherNoms("ENSUITE", ensuite);
	return 0;
}
