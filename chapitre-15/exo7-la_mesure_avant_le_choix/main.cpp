// Mesure le cout d'une pile d'instantanes et le compare au budget accorde.
#include <cstdint>
#include <iostream>
#include <string>

// Arrondi au centieme en entiers : une moitie exacte monte toujours.
static std::string EnMio(std::uint64_t octets) {
	const std::uint64_t mio = 1048576;
	const std::uint64_t centiemes = (octets * 100 + mio / 2) / mio;
	const std::uint64_t reste = centiemes % 100;
	const std::string zero = reste < 10 ? "0" : "";
	return std::to_string(centiemes / 100) + "." + zero + std::to_string(reste);
}

int main() {
	std::uint64_t taille = 0;
	std::uint64_t profondeur = 0;
	std::uint64_t budget = 0;
	std::cin >> taille >> profondeur >> budget;
	const std::uint64_t parElement = taille * profondeur;

	std::uint64_t planches = 0;
	std::uint64_t n = 0;
	while (std::cin >> n) {
		++planches;
		const std::uint64_t cout = parElement * n;
		const std::string verdict = cout <= budget ? "INSTANTANE" : "INVERSE";
		std::cout << n << " COUT " << cout << " MIO " << EnMio(cout);
		std::cout << " VERDICT " << verdict << '\n';
	}

	const std::uint64_t seuil = parElement > 0 ? budget / parElement : 0;
	std::cout << "PLANCHES " << planches << '\n';
	std::cout << "PAR_ELEMENT " << parElement << '\n';
	std::cout << "SEUIL " << seuil << '\n';
	return 0;
}
