// Reconnait un STL binaire a sa taille, predit un export, trie les proprietes d'une source.
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// 80 octets d'en-tete, 4 octets de compte, puis 50 octets par triangle, sur 64 bits.
static std::uint64_t TailleBinaire(std::uint64_t triangles) {
	return 84 + 50 * triangles;
}

static void AfficherListe(const std::string& titre, const std::vector<std::string>& mots) {
	std::cout << titre;
	if (mots.empty()) {
		std::cout << " AUCUNE";
	}
	for (const std::string& mot : mots) {
		std::cout << ' ' << mot;
	}
	std::cout << '\n';
}

int main() {
	std::uint64_t binaires = 0;
	std::uint64_t textes = 0;
	std::uint64_t sommets = 0;

	// Lecture ligne par ligne : une ligne SOURCE peut n'avoir aucune propriete.
	std::string ligne;
	while (std::getline(std::cin, ligne)) {
		std::istringstream flux(ligne);
		std::string forme;
		flux >> forme;
		if (forme == "FICHIER") {
			std::string nom;
			std::uint64_t taille = 0;
			std::uint64_t n = 0;
			flux >> nom >> taille >> n;
			if (taille == TailleBinaire(n)) {
				++binaires;
				sommets += 3 * n;
				std::cout << nom << " BINAIRE " << n << " TRIANGLES " << 3 * n << " SOMMETS\n";
			} else {
				++textes;
				std::cout << nom << " TEXTE\n";
			}
		} else if (forme == "EXPORT") {
			std::string nom;
			std::uint64_t triangles = 0;
			flux >> nom >> triangles;
			std::cout << nom << " TAILLE " << TailleBinaire(triangles) << '\n';
		} else if (forme == "SOURCE") {
			std::vector<std::string> gardees;
			std::vector<std::string> perdues;
			std::string propriete;
			while (flux >> propriete) {
				if (propriete == "POSITION" || propriete == "NORMALE") {
					gardees.push_back(propriete);
				} else {
					perdues.push_back(propriete);
				}
			}
			AfficherListe("GARDE", gardees);
			AfficherListe("PERDU", perdues);
		}
	}

	std::cout << "BINAIRES " << binaires << '\n';
	std::cout << "TEXTES " << textes << '\n';
	std::cout << "SOMMETS " << sommets << '\n';
	return 0;
}
