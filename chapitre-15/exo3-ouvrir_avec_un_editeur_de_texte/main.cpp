// Lit un fichier OBJ ligne par ligne et resume ce qu'il contient vraiment.
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// Un coin s'ecrit a, a/b, a//c ou a/b/c : il emploie une UV si b n'est pas vide.
static bool PorteUneUv(const std::string& coin) {
	const std::size_t barre = coin.find('/');
	if (barre == std::string::npos || barre + 1 >= coin.size()) {
		return false;
	}
	return coin[barre + 1] != '/';
}

int main() {
	long long sommets = 0;
	long long uv = 0;
	long long normales = 0;
	long long faces = 0;
	long long triangles = 0;
	bool uvUtilisees = false;
	std::vector<std::string> objets;

	std::string ligne;
	while (std::getline(std::cin, ligne)) {
		std::istringstream flux(ligne);
		std::string mot;
		flux >> mot;
		if (mot == "v") {
			++sommets;
		} else if (mot == "vt") {
			++uv;
		} else if (mot == "vn") {
			++normales;
		} else if (mot == "f") {
			++faces;
			long long coins = 0;
			std::string coin;
			while (flux >> coin) {
				++coins;
				if (PorteUneUv(coin)) {
					uvUtilisees = true;
				}
			}
			// Decoupe en eventail : k coins donnent k - 2 triangles.
			if (coins > 2) {
				triangles += coins - 2;
			}
		} else if (mot == "o") {
			std::string nom;
			flux >> nom;
			objets.push_back(nom);
		}
	}

	std::cout << "SOMMETS " << sommets << '\n';
	std::cout << "UV " << uv << '\n';
	std::cout << "NORMALES " << normales << '\n';
	std::cout << "FACES " << faces << '\n';
	std::cout << "TRIANGLES " << triangles << '\n';
	std::cout << "UV_UTILISEES " << (uvUtilisees ? "OUI" : "NON") << '\n';
	std::cout << "OBJETS " << objets.size();
	for (const std::string& nom : objets) {
		std::cout << ' ' << nom;
	}
	std::cout << '\n';
	return 0;
}
