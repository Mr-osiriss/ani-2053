// Pose les trois questions dans l'ordre et s'arrete a la premiere qui tranche.
#include <iostream>
#include <map>
#include <string>

struct Question {
	std::string cause;
	std::string action;
	std::string verification;
};

int main() {
	const Question questions[3] = {
		{"FORMAT", "CHANGER_DE_FORMAT", "LIRE_LA_NORME"},
		{"EXPORTATEUR", "PARLER_A_L_ARTISTE", "OUVRIR_LES_OCTETS"},
		{"CHARGEUR", "CORRIGER_LE_CHARGEUR", "LIRE_LE_CHARGEUR"},
	};

	int n = 0;
	std::cin >> n;
	std::map<std::string, int> compte;
	long long total = 0;
	for (int i = 0; i < n; ++i) {
		std::string propriete;
		std::string reponses[3];
		std::cin >> propriete >> reponses[0] >> reponses[1] >> reponses[2];

		int rang = 0;
		while (rang < 3 && reponses[rang] == "OUI") {
			++rang;
		}

		std::string cause = "INEXPLIQUE";
		std::string action = "CHERCHER_AILLEURS";
		int posees = 3;
		if (rang < 3) {
			const bool inconnue = reponses[rang] == "?";
			cause = inconnue ? "A_VERIFIER" : questions[rang].cause;
			action = inconnue ? questions[rang].verification : questions[rang].action;
			posees = rang + 1;
		}
		++compte[cause];
		total += posees;
		std::cout << propriete << ' ' << cause << ' ' << action << ' ' << posees << '\n';
	}

	const int horsDeCause = compte["FORMAT"] + compte["EXPORTATEUR"];
	std::cout << "FORMAT " << compte["FORMAT"] << '\n';
	std::cout << "EXPORTATEUR " << compte["EXPORTATEUR"] << '\n';
	std::cout << "CHARGEUR " << compte["CHARGEUR"] << '\n';
	std::cout << "INEXPLIQUE " << compte["INEXPLIQUE"] << '\n';
	std::cout << "A_VERIFIER " << compte["A_VERIFIER"] << '\n';
	std::cout << "QUESTIONS " << total << '\n';
	std::cout << "CHARGEUR_HORS_DE_CAUSE " << horsDeCause << '\n';
	return 0;
}
