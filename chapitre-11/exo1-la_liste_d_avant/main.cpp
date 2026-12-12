#include <iostream>
#include <set>
#include <string>
#include <vector>

static std::vector<std::string> LireListe()
{
    std::string mot;
    long long n = 0;
    std::vector<std::string> liste;
    if (!(std::cin >> mot >> n)) {
        return liste;
    }
    for (long long i = 0; i < n; ++i) {
        std::string cle;
        std::cin >> cle;
        liste.push_back(cle);
    }
    return liste;
}

int main()
{
    const std::vector<std::string> avant = LireListe();
    const std::vector<std::string> corrigeListe = LireListe();
    const std::vector<std::string> apresListe = LireListe();
    const std::set<std::string> corrige(corrigeListe.begin(), corrigeListe.end());
    const std::set<std::string> apres(apresListe.begin(), apresListe.end());
    const std::set<std::string> avantSet(avant.begin(), avant.end());
    long long vraies = 0;
    long long fausses = 0;
    long long oubliees = 0;
    for (std::size_t i = 0; i < avant.size(); ++i) {
        const std::string& cle = avant[i];
        std::string categorie;
        if (corrige.count(cle) > 0) {
            categorie = "DEVENUE_FAUSSE";
            ++fausses;
        } else if (apres.count(cle) > 0) {
            categorie = "ENCORE_VRAIE";
            ++vraies;
        } else {
            categorie = "OUBLIEE";
            ++oubliees;
        }
        std::cout << (i + 1) << " " << cle << " " << categorie << "\n";
    }
    long long nouvelles = 0;
    for (const auto& cle : apres) {
        if (avantSet.count(cle) == 0) {
            ++nouvelles;
        }
    }
    long long part = 0;
    if (vraies + oubliees > 0) {
        part = 100 * oubliees / (vraies + oubliees);
    }
    std::cout << "VRAIES " << vraies << "\n";
    std::cout << "FAUSSES " << fausses << "\n";
    std::cout << "OUBLIEES " << oubliees << "\n";
    std::cout << "NOUVELLES " << nouvelles << "\n";
    std::cout << "PART_OUBLIEE " << part << "\n";
    return 0;
}