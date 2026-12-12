#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main()
{
    std::string mot;
    std::string mode;
    long long intervalle = 1;
    std::string document;
    std::cin >> mot >> mode >> mot >> intervalle >> mot >> document;
    const bool naif = (mode == "NAIF");
    std::vector<std::pair<long long, std::string>> evenements;
    long long s = 0;
    std::string quoi;
    while (std::cin >> s >> quoi) {
        evenements.push_back(std::make_pair(s, quoi));
    }
    std::string courant = document;
    long long dansDocument = 0;
    long long v = 0;
    bool etoile = false;
    long long ecoule = 0;
    bool change = false;
    long long fin = 0;
    std::size_t idx = 0;
    bool fini = evenements.empty();
    for (long long sec = 0; !fini; ++sec) {
        while (idx < evenements.size() && evenements[idx].first == sec) {
            const std::string& e = evenements[idx].second;
            ++idx;
            if (e == "FIN") {
                fin = sec;
                fini = true;
                break;
            }
            if (e == "CHANGE") {
                ++v;
                change = true;
                etoile = true;
            } else if (e == "CTRL_S") {
                std::cout << sec << " MANUEL " << courant << " " << v << "\n";
                if (courant == document) {
                    dansDocument = v;
                }
                etoile = false;
                change = false;
                ecoule = 0;
            }
        }
        if (fini) {
            break;
        }
        if (idx >= evenements.size()) {
            fini = true;
            fin = sec;
            break;
        }
        if (sec >= 1) {
            ++ecoule;
            if (change && ecoule >= intervalle) {
                const std::string secours = courant + ".auto";
                std::cout << sec << " AUTO " << secours << " " << v << "\n";
                if (secours == document) {
                    dansDocument = v;
                }
                change = false;
                ecoule = 0;
                if (naif) {
                    courant = secours;
                    etoile = false;
                }
            }
        }
    }
    std::cout << "FIN " << fin << "\n";
    std::cout << "CHEMIN_COURANT " << courant << "\n";
    std::cout << "ETOILE " << (etoile ? "OUI" : "NON") << "\n";
    std::cout << "DOCUMENT " << dansDocument << " SUR " << v << "\n";
    std::cout << "HORS_DOCUMENT " << (v - dansDocument) << "\n";
    return 0;
}