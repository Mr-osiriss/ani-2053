#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Patch {
    std::string nom;
    long long lignes = 0;
    long long contacts = 0;
    long long touchees = 0;
};

int main()
{
    std::vector<Patch> patchs;
    bool existant = false;
    bool dansBloc = false;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        const std::string::size_type debut = ligne.find_first_not_of(" \t");
        if (debut == std::string::npos) {
            continue;
        }
        ligne = ligne.substr(debut);
        const char signe = ligne[0];
        if (signe == '+' || signe == '-') {
            if (patchs.empty()) {
                continue;
            }
            Patch& p = patchs.back();
            ++p.lignes;
            if (existant) {
                if (!dansBloc) {
                    ++p.contacts;
                    dansBloc = true;
                }
                if (signe == '-') {
                    ++p.touchees;
                }
            }
            continue;
        }
        if (signe == '=') {
            dansBloc = false;
            continue;
        }
        std::istringstream in(ligne);
        std::string mot;
        std::string nom;
        in >> mot >> nom;
        if (mot == "PATCH") {
            Patch p;
            p.nom = nom;
            patchs.push_back(p);
            existant = false;
            dansBloc = false;
        } else if (mot == "FICHIER") {
            std::string genre;
            in >> genre;
            existant = (genre == "EXISTANT");
            dansBloc = false;
        }
    }
    if (patchs.empty()) {
        std::cout << "AUCUN\n";
        return 0;
    }
    std::size_t plusSur = 0;
    std::size_t plusCourt = 0;
    for (std::size_t i = 0; i < patchs.size(); ++i) {
        const Patch& p = patchs[i];
        const long long risque = p.contacts + p.touchees;
        std::cout << p.nom << " LIGNES " << p.lignes << " CONTACTS " << p.contacts;
        std::cout << " TOUCHEES " << p.touchees << " RISQUE " << risque;
        std::cout << " VERDICT " << (p.touchees == 0 ? "AJOUT" : "MODIFICATION") << "\n";
        const Patch& s = patchs[plusSur];
        if (risque < s.contacts + s.touchees) {
            plusSur = i;
        }
        if (p.lignes < patchs[plusCourt].lignes) {
            plusCourt = i;
        }
    }
    std::cout << "LE_PLUS_SUR " << patchs[plusSur].nom << "\n";
    std::cout << "LE_PLUS_COURT " << patchs[plusCourt].nom << "\n";
    return 0;
}