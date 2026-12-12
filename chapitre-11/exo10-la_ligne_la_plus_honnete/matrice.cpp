#include <algorithm>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Entree {
    std::string nom;
    long long valeur = 0;
    long long cout = 0;
    std::string etiquette;
    std::string genre;
    std::string cible;
    std::string raison;
    int caseRang = 0;
    int etiquetteRang = 0;
    long long ordre = 0;
};

static int RangEtiquette(const std::string& e)
{
    if (e == "MESUREE") {
        return 0;
    }
    if (e == "OBSERVEE") {
        return 1;
    }
    return 2;
}

int main()
{
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    std::string reste;
    std::getline(std::cin, reste);
    std::vector<Entree> entrees;
    for (long long i = 0; i < n; ++i) {
        std::string ligne;
        if (!std::getline(std::cin, ligne)) {
            break;
        }
        std::istringstream in(ligne);
        Entree e;
        in >> e.nom >> e.valeur >> e.cout >> e.etiquette >> e.genre;
        if (e.genre == "SOCLE") {
            in >> e.cible;
        }
        e.ordre = i;
        if (e.genre == "REECRITURE") {
            e.raison = "reecriture";
        } else if (e.genre == "CHOIX") {
            e.raison = "choix";
        } else if (e.etiquette == "-") {
            e.raison = "sans_etiquette";
        }
        entrees.push_back(e);
    }
    std::map<std::string, long long> manquesGardes;
    for (const auto& e : entrees) {
        if (e.raison.empty() && e.genre == "MANQUE") {
            manquesGardes[e.nom] = e.valeur;
        }
    }
    std::vector<Entree> gardees;
    for (auto e : entrees) {
        if (!e.raison.empty()) {
            continue;
        }
        if (e.genre == "SOCLE") {
            auto it = manquesGardes.find(e.cible);
            if (it != manquesGardes.end() && it->second > e.valeur) {
                e.valeur = it->second;
            }
        }
        const bool forte = e.valeur >= 3;
        const bool eleve = e.cout >= 3;
        e.caseRang = (forte ? 0 : 2) + (eleve ? 1 : 0);
        e.etiquetteRang = RangEtiquette(e.etiquette);
        gardees.push_back(e);
    }
    std::sort(gardees.begin(), gardees.end(), [](const Entree& a, const Entree& b) {
        if (a.caseRang != b.caseRang) {
            return a.caseRang < b.caseRang;
        }
        if (a.etiquetteRang != b.etiquetteRang) {
            return a.etiquetteRang < b.etiquetteRang;
        }
        if (a.valeur != b.valeur) {
            return a.valeur > b.valeur;
        }
        if (a.cout != b.cout) {
            return a.cout < b.cout;
        }
        return a.ordre < b.ordre;
    });
    const char* cases[4] = {"MAINTENANT", "DECOUPER", "EN_PASSANT", "ON_NE_LE_FAIT_PAS"};
    bool refus = false;
    for (const auto& e : gardees) {
        if (e.caseRang == 3) {
            refus = true;
        }
        std::cout << cases[e.caseRang] << " " << e.nom << " " << e.etiquette << "\n";
    }
    for (const auto& e : entrees) {
        if (!e.raison.empty()) {
            std::cout << "HORS_LISTE " << e.nom << " " << e.raison << "\n";
        }
    }
    std::cout << "VERDICT " << (refus ? "HONNETE" : "COMPLAISANT") << "\n";
    return 0;
}