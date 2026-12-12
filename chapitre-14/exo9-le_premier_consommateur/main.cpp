#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

int main()
{
    std::set<std::string> offres;
    std::vector<std::string> ordre;
    std::map<std::string, long long> calculs;
    long long appels = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream in(ligne);
        std::string a, b, c;
        if (!(in >> a >> b)) continue;
        if (a == "OFFRE") {
            offres.insert(b);
        } else if (in >> c) {
            if (b == "CALCULE") {
                if (calculs.find(c) == calculs.end()) ordre.push_back(c);
                ++calculs[c];
            } else if (b == "APPELLE") {
                ++appels;
            }
        }
    }
    long long manques = 0, doublons = 0, meilleur = 0;
    std::string premier = "AUCUN";
    for (const auto& nom : ordre) {
        long long k = calculs[nom];
        if (offres.count(nom)) {
            ++doublons;
            std::cout << nom << " DOUBLON " << k << "\n";
        } else {
            ++manques;
            std::cout << nom << " MANQUE " << k << "\n";
            if (k > meilleur) { meilleur = k; premier = nom; }
        }
    }
    std::cout << "APPELS " << appels << "\n"
              << "MANQUES " << manques << "\n"
              << "DOUBLONS " << doublons << "\n"
              << "PREMIER_MANQUE " << premier << "\n";
    return 0;
}