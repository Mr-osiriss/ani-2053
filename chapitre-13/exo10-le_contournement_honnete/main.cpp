#include <iostream>
#include <map>
#include <sstream>
#include <string>

int main()
{
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    long long descendre = 0;
    long long contourner = 0;
    long long chercher = 0;
    long long honnetes = 0;
    for (long long i = 0; i < n; ++i) {
        std::string ligne;
        if (!std::getline(std::cin >> std::ws, ligne)) {
            break;
        }
        std::istringstream in(ligne);
        std::string nom;
        in >> nom;
        std::map<std::string, std::string> champs;
        std::string cle;
        std::string valeur;
        while (in >> cle >> valeur) {
            champs[cle] = valeur;
        }
        long long c = 0;
        long long l = 0;
        long long f = 0;
        std::istringstream(champs["CORRECTION"]) >> c;
        std::istringstream(champs["LIVRAISON"]) >> l;
        std::istringstream(champs["FICHIERS"]) >> f;
        std::string decision;
        if (champs["DROIT"] != "OUI") {
            decision = "CONTOURNER";
        } else if (champs["TEMOIN"] != "OUI") {
            decision = "CHERCHER";
        } else if (c > l) {
            decision = "CONTOURNER_ET_TICKET";
        } else {
            decision = "DESCENDRE";
        }
        std::cout << nom << " " << decision;
        if (decision == "CONTOURNER" || decision == "CONTOURNER_ET_TICKET") {
            ++contourner;
            std::string qualite;
            if (champs["COMMENTAIRE"] != "OUI") {
                qualite = "SILENCIEUX";
            } else if (f > 1 || champs["REVERSIBLE"] != "OUI") {
                qualite = "DEUXIEME_COUCHE";
            } else if (champs["RETRAIT"] != "OUI") {
                qualite = "SANS_RETRAIT";
            } else {
                qualite = "HONNETE";
                ++honnetes;
            }
            std::cout << " " << qualite;
        } else if (decision == "CHERCHER") {
            ++chercher;
        } else {
            ++descendre;
        }
        if (decision != "CHERCHER" && champs["GENRE"] == "CONCEPTION") {
            std::cout << " ANNONCER";
        }
        std::cout << "\n";
    }
    std::cout << "DESCENDRE " << descendre << "\n";
    std::cout << "CONTOURNER " << contourner << "\n";
    std::cout << "CHERCHER " << chercher << "\n";
    std::cout << "HONNETES " << honnetes << "\n";
    return 0;
}