// Compare, pour chaque operation, le cout de l'inverse et celui de l'instantane.
#include <iostream>
#include <set>
#include <string>

static long long CoutInverse(const std::string& op, long long k, long long taille) {
	if (op == "DEPLACER") {
		return 8 + 4 * k;
	}
	if (op == "TOURNER") {
		return 4 + 4 * k;
	}
	if (op == "REORDONNER") {
		return 8;
	}
	if (op == "SUPPRIMER") {
		return k * (taille + 4);
	}
	if (op == "RANGER") {
		return 12 * k;
	}
	return 4 * k;
}

int main() {
	long long elements = 0;
	long long taille = 0;
	int m = 0;
	std::cin >> elements >> taille >> m;

	long long totalInverse = 0;
	long long totalInstantane = 0;
	int plusCheres = 0;
	std::set<std::string> genres;
	for (int i = 0; i < m; ++i) {
		std::string op;
		long long k = 0;
		std::cin >> op;
		if (op != "REORDONNER") {
			std::cin >> k;
		}
		genres.insert(op);

		// L'instantane copie la planche telle qu'elle est avant l'operation.
		const long long inverse = CoutInverse(op, k, taille);
		const long long instantane = elements * taille;
		totalInverse += inverse;
		totalInstantane += instantane;

		std::string retenu = "INVERSE";
		if (inverse >= instantane) {
			retenu = "INSTANTANE";
			++plusCheres;
		}
		std::cout << op << " INVERSE " << inverse << " INSTANTANE " << instantane;
		std::cout << " RETENU " << retenu << '\n';

		if (op == "SUPPRIMER") {
			elements -= k;
		} else if (op == "AJOUTER") {
			elements += k;
		}
	}

	std::cout << "TOTAL_INVERSE " << totalInverse << '\n';
	std::cout << "TOTAL_INSTANTANE " << totalInstantane << '\n';
	std::cout << "INVERSES_A_ECRIRE " << genres.size() << '\n';
	std::cout << "PLUS_CHERES " << plusCheres << '\n';
	std::cout << "ELEMENTS " << elements << '\n';
	return 0;
}
