#include <iostream>
#include <set>
#include <string>
#include <vector>

int main()
{
    std::string mot;
    long long k = 0;
    std::cin >> mot >> k;
    std::set<std::string> intouchables;
    for (long long i = 0; i < k; ++i) {
        std::string x;
        std::cin >> x;
        intouchables.insert(x);
    }
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    const std::set<std::string> glue = {"FENETRE", "SOURIS", "CLAVIER", "GPU"};
    const std::set<std::string> action = {"DISQUE", "HORLOGE", "RESEAU"};
    long long purs = 0;
    long long aRevoir = 0;
    long long filets = 0;
    std::vector<std::string> prets;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long b = 0;
        if (!(std::cin >> nom >> b)) {
            break;
        }
        bool besoinGlue = false;
        bool besoinAction = false;
        for (long long j = 0; j < b; ++j) {
            std::string besoin;
            std::cin >> besoin;
            if (glue.count(besoin) > 0) {
                besoinGlue = true;
            }
            if (action.count(besoin) > 0) {
                besoinAction = true;
            }
        }
        long long t = 0;
        std::cin >> t;
        std::string touche;
        for (long long j = 0; j < t; ++j) {
            std::string partie;
            std::cin >> partie;
            if (touche.empty() && intouchables.count(partie) > 0) {
                touche = partie;
            }
        }
        long long e = 0;
        std::cin >> e;
        std::string lieu = "FICHIER_PUR";
        if (besoinGlue) {
            lieu = "GLUE";
        } else if (besoinAction) {
            lieu = "DECOUPER";
        } else {
            ++purs;
        }
        std::cout << nom << " " << lieu;
        if (touche.empty()) {
            std::cout << " INTACT";
        } else {
            ++aRevoir;
            std::cout << " REVOIR " << touche;
        }
        if (e == 0) {
            ++filets;
            std::cout << " FILET_D_ABORD\n";
        } else {
            std::cout << " FILET_EXISTANT\n";
            if (touche.empty()) {
                prets.push_back(nom);
            }
        }
    }
    std::cout << "PURS " << purs << "\n";
    std::cout << "A_REVOIR " << aRevoir << "\n";
    std::cout << "FILETS_A_POSER " << filets << "\n";
    std::cout << "PRETS";
    if (prets.empty()) {
        std::cout << " AUCUN";
    }
    for (const auto& p : prets) {
        std::cout << " " << p;
    }
    std::cout << "\n";
    return 0;
}