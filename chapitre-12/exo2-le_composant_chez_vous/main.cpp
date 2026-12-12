#include <iostream>
#include <string>

int main()
{
    std::string mot;
    std::string motDoc;
    std::string chemin;
    long long intervalle = 1;
    std::cin >> mot >> intervalle >> motDoc >> chemin;
    long long ecoule = 0;
    long long t = 0;
    bool change = false;
    bool disqueOk = true;
    long long sauvegardes = 0;
    long long echecs = 0;
    std::string commande;
    while (std::cin >> commande) {
        if (commande == "TOUCH") {
            change = true;
        } else if (commande == "TICK") {
            long long d = 0;
            std::cin >> d;
            if (d > 0) {
                ecoule += d;
                t += d;
            }
            if (change && ecoule >= intervalle) {
                if (disqueOk) {
                    std::cout << t << " SECOURS\n";
                    ++sauvegardes;
                    change = false;
                    ecoule = 0;
                } else {
                    std::cout << t << " ECHEC\n";
                    ++echecs;
                }
            }
        } else if (commande == "CTRL_S") {
            if (disqueOk) {
                std::cout << t << " MANUELLE\n";
                change = false;
                ecoule = 0;
            } else {
                std::cout << t << " MANUELLE_ECHEC\n";
                ++echecs;
            }
        } else if (commande == "DISQUE") {
            std::string etat;
            std::cin >> etat;
            disqueOk = (etat == "OK");
        }
    }
    std::string nom = chemin + ".auto";
    if (chemin == "-" || chemin.empty()) {
        nom = "planche-sans-nom.nkref.auto";
    }
    std::cout << "SAUVEGARDES " << sauvegardes << "\n";
    std::cout << "ECHECS " << echecs << "\n";
    std::cout << "EN_ATTENTE " << (change ? "OUI" : "NON") << "\n";
    std::cout << "SECOURS_NOM " << nom << "\n";
    return 0;
}