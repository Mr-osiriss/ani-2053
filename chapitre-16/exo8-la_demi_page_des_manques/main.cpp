// Relit la demi-page des manques : excuses, promesses de date, jargon.
#include <iostream>
#include <set>
#include <string>
#include <vector>

static const std::set<std::string> EXCUSES = {
	"désolé", "désolée", "désolés", "malheureusement", "pardon", "excusez", "hélas"};

static const std::set<std::string> PROMESSES = {
	"bientôt", "prochaine", "prochainement", "futur", "future", "ultérieurement"};

static const std::set<std::string> JARGON = {
	"texture", "sérialiser", "sérialisation", "importer", "instance",
	"compiler", "pointeur", "mémoire", "bibliothèque", "shader"};

// Nombre d'octets du caractere UTF-8 qui commence par cet octet.
static std::size_t TailleCaractere(unsigned char octet) {
	if (octet >= 0xF0) {
		return 4;
	}
	if (octet >= 0xE0) {
		return 3;
	}
	if (octet >= 0xC0) {
		return 2;
	}
	return 1;
}

// Les lettres accentuees du francais tiennent sur deux octets (U+00C0 a U+024F).
// Les guillemets, tirets et apostrophes typographiques sont hors de cette plage.
static bool EstLettreOuChiffre(const std::string& caractere) {
	const unsigned char premier = static_cast<unsigned char>(caractere[0]);
	if (caractere.size() == 1) {
		const bool minuscule = premier >= 'a' && premier <= 'z';
		const bool majuscule = premier >= 'A' && premier <= 'Z';
		const bool chiffre = premier >= '0' && premier <= '9';
		return minuscule || majuscule || chiffre;
	}
	if (caractere.size() != 2) {
		return false;
	}
	const unsigned char second = static_cast<unsigned char>(caractere[1]);
	const int code = (premier & 0x1F) * 64 + (second & 0x3F);
	const bool signe = code == 0xD7 || code == 0xF7;
	return code >= 0xC0 && code <= 0x24F && !signe;
}

static std::vector<std::string> DecouperMots(const std::string& ligne) {
	std::vector<std::string> mots;
	std::string mot;
	std::size_t i = 0;
	while (i < ligne.size()) {
		const std::size_t taille = TailleCaractere(static_cast<unsigned char>(ligne[i]));
		std::string caractere = ligne.substr(i, taille);
		i += taille;
		if (EstLettreOuChiffre(caractere)) {
			if (caractere[0] >= 'A' && caractere[0] <= 'Z') {
				caractere[0] = static_cast<char>(caractere[0] - 'A' + 'a');
			}
			mot += caractere;
		} else if (!mot.empty()) {
			mots.push_back(mot);
			mot.clear();
		}
	}
	if (!mot.empty()) {
		mots.push_back(mot);
	}
	return mots;
}

static bool EstAnnee(const std::string& mot) {
	return mot.size() == 4 && mot.compare(0, 2, "20") == 0
		   && mot.find_first_not_of("0123456789") == std::string::npos;
}

int main() {
	int lignes = 0;
	int excuses = 0;
	int promesses = 0;
	int jargons = 0;
	std::string ligne;
	while (std::getline(std::cin, ligne)) {
		if (ligne.find_first_not_of(" \t\r\v\f") == std::string::npos) {
			continue;
		}
		++lignes;
		bool excuse = false;
		bool promesse = false;
		bool jargon = false;
		for (const std::string& mot : DecouperMots(ligne)) {
			excuse = excuse || EXCUSES.count(mot) > 0;
			promesse = promesse || PROMESSES.count(mot) > 0 || EstAnnee(mot);
			jargon = jargon || JARGON.count(mot) > 0;
		}
		std::cout << lignes;
		if (excuse) {
			std::cout << " EXCUSE";
			++excuses;
		}
		if (promesse) {
			std::cout << " PROMESSE";
			++promesses;
		}
		if (jargon) {
			std::cout << " JARGON";
			++jargons;
		}
		if (!excuse && !promesse && !jargon) {
			std::cout << " OK";
		}
		std::cout << '\n';
	}

	const bool tropLong = lignes > 20;
	std::string verdict = "A_RECRIRE";
	if (lignes == 0) {
		verdict = "VIDE";
	} else if (excuses + promesses + jargons == 0 && !tropLong) {
		verdict = "HONNETE";
	}
	std::cout << "LIGNES " << lignes << '\n';
	std::cout << "EXCUSES " << excuses << '\n';
	std::cout << "PROMESSES " << promesses << '\n';
	std::cout << "JARGONS " << jargons << '\n';
	std::cout << "LONGUEUR " << (tropLong ? "TROP_LONG" : "OK") << '\n';
	std::cout << "VERDICT " << verdict << '\n';
	return 0;
}
