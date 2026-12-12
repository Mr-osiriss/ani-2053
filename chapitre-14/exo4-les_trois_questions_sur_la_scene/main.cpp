#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

static void ajouter(std::vector<std::string>& liste, const std::string& nom)
{
    for (const auto& x : liste)
        if (x == nom) return;
    liste.push_back(nom);
}

int main()
{
    std::vector<std::string> membres, methodes;
    std::set<std::string> publiques, appelants, applis;
    bool moteur = false;
    long long corps = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream in(ligne);
        std::string genre, nom;
        if (!(in >> genre >> nom)) continue;
        if (genre == "MEMBRE") {
            ajouter(membres, nom);
        } else if (genre == "METHODE") {
            std::string acces;
            in >> acces;
            ajouter(methodes, nom);
            if (acces == "PUBLIQUE") publiques.insert(nom);
        } else if (genre == "CORPS") {
            long long n = 0;
            if (in >> n) corps += n;
        } else if (genre == "APPEL") {
            appelants.insert(nom);
            if (nom.compare(0, 7, "Engine/") == 0 || nom.compare(0, 7, "Kernel/") == 0) {
                moteur = true;
            } else if (nom.compare(0, 13, "Applications/") == 0) {
                std::string reste = nom.substr(13);
                applis.insert(reste.substr(0, reste.find('/')));
            }
        }
    }
    std::cout << "POSSEDE " << membres.size();
    for (const auto& m : membres) std::cout << " " << m;
    std::cout << "\nAPPELE_PAR ";
    if (appelants.empty()) std::cout << "PERSONNE";
    else if (moteur) std::cout << "MOTEUR";
    else if (applis.size() == 1) std::cout << "UNE_APPLICATION " << *applis.begin();
    else std::cout << "APPLICATIONS " << applis.size();
    std::cout << "\nAPPELANTS " << appelants.size();
    std::vector<std::string> promesses;
    for (const auto& m : methodes)
        if (publiques.count(m)) promesses.push_back(m);
    std::cout << "\nPROMET " << promesses.size();
    for (const auto& p : promesses) std::cout << " " << p;
    std::cout << "\nCORPS_EVITES " << corps
              << "\nVERDICT " << (membres.size() <= 3 ? "SIMPLE" : "RICHE") << "\n";
    return 0;
}