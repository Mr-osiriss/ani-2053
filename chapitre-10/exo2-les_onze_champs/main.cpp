#include <iostream>
#include <string>

int main()
{
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    long long restent = 0;
    long long changes = 0;
    for (long long k = 1; k <= n; ++k) {
        long long id = 0;
        std::string x;
        std::string y;
        std::string echelle;
        std::string rotation;
        std::string opacite;
        std::string miroirX;
        std::string miroirY;
        std::string largeur;
        std::string hauteur;
        std::string selectionne;
        std::string chemin;
        long long octets = 0;
        std::cin >> id >> x >> y >> echelle >> rotation >> opacite;
        std::cin >> miroirX >> miroirY >> largeur >> hauteur;
        std::cin >> selectionne >> chemin >> octets;
        if (octets == 0) {
            std::cout << "ITEM " << k << " SAUTE\n";
            continue;
        }
        ++restent;
        std::string champs;
        if (id != 0) {
            champs += " id";
            ++changes;
        }
        if (selectionne == "1") {
            champs += " selected";
            ++changes;
        }
        if (chemin != "-") {
            champs += " sourcePath";
            ++changes;
        }
        if (champs.empty()) {
            champs = " AUCUN";
        }
        std::cout << "ITEM " << k << " " << restent << champs << "\n";
    }
    std::cout << "RESTENT " << restent << "\n";
    std::cout << "CHANGES " << changes << "\n";
    return 0;
}