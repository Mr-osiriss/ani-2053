#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Piege {
    std::set<std::string> applis;
    long long commentaires = 0;
    bool aCorrection = false;
    std::string endroit;
    long long appelants = 0;
};

int main()
{
    std::vector<std::string> ordre;
    std::map<std::string, Piege> pieges;
    long long n = 0;
    if (!(std::cin >> n)) n = 0;
    for (long long i = 0; i < n; ++i) {
        std::string appli, lieu, etiquette;
        if (!(std::cin >> appli >> lieu >> etiquette)) break;
        if (pieges.find(etiquette) == pieges.end()) ordre.push_back(etiquette);
        Piege& p = pieges[etiquette];
        p.applis.insert(appli);
        ++p.commentaires;
    }
    long long m = 0;
    if (!(std::cin >> m)) m = 0;
    for (long long i = 0; i < m; ++i) {
        std::string etiquette, endroit;
        long long appelants = 0;
        if (!(std::cin >> etiquette >> endroit >> appelants)) break;
        auto it = pieges.find(etiquette);
        if (it == pieges.end()) continue;
        Piege& p = it->second;
        if (!p.aCorrection || appelants < p.appelants) {
            p.aCorrection = true;
            p.endroit = endroit;
            p.appelants = appelants;
        }
    }
    long long biblio = 0, locaux = 0, evites = 0, casse = 0;
    for (const auto& e : ordre) {
        const Piege& p = pieges[e];
        if (p.applis.size() >= 2) {
            ++biblio;
            evites += p.commentaires;
            std::cout << e << " BIBLIOTHEQUE " << p.applis.size() << " CORRIGER ";
            if (p.aCorrection) {
                std::cout << p.endroit << " CASSE " << p.appelants << "\n";
                casse += p.appelants;
            } else {
                std::cout << "AUCUN\n";
            }
        } else {
            ++locaux;
            std::cout << e << " LOCAL " << p.applis.size() << "\n";
        }
    }
    std::cout << "BIBLIOTHEQUE " << biblio << "\n"
              << "LOCAUX " << locaux << "\n"
              << "COMMENTAIRES_EVITES " << evites << "\n"
              << "CASSE_TOTAL " << casse << "\n";
    return 0;
}