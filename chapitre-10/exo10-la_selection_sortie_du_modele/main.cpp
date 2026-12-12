#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

enum Mode { DANS_ITEM, PAR_INDEX, PAR_ID };

struct Conception {
    Mode mode = DANS_ITEM;
    std::vector<std::string> planche;
    std::vector<bool> drapeaux;
    std::set<long long> index;
    std::set<std::string> noms;

    bool Existe(long long i) const
    {
        return i >= 0 && i < static_cast<long long>(planche.size());
    }

    bool Choisie(std::size_t i) const
    {
        if (mode == DANS_ITEM) {
            return drapeaux[i];
        }
        if (mode == PAR_INDEX) {
            return index.count(static_cast<long long>(i)) > 0;
        }
        return noms.count(planche[i]) > 0;
    }

    void Vider()
    {
        for (std::size_t i = 0; i < drapeaux.size(); ++i) {
            drapeaux[i] = false;
        }
        index.clear();
        noms.clear();
    }

    void Choisir(long long i)
    {
        if (!Existe(i)) {
            return;
        }
        const std::size_t u = static_cast<std::size_t>(i);
        drapeaux[u] = true;
        index.insert(i);
        noms.insert(planche[u]);
    }

    void Retirer(std::size_t u)
    {
        planche.erase(planche.begin() + static_cast<long>(u));
        drapeaux.erase(drapeaux.begin() + static_cast<long>(u));
    }

    void Jouer(const std::string& op, std::istringstream& in)
    {
        if (op == "AJOUTE") {
            std::string nom;
            in >> nom;
            planche.push_back(nom);
            drapeaux.push_back(false);
        } else if (op == "CLIC") {
            long long i = -1;
            in >> i;
            Vider();
            Choisir(i);
        } else if (op == "AJOUTE_SEL") {
            long long i = -1;
            in >> i;
            Choisir(i);
        } else if (op == "ECHANGE") {
            long long i = -1;
            long long j = -1;
            in >> i >> j;
            if (Existe(i) && Existe(j)) {
                const std::size_t a = static_cast<std::size_t>(i);
                const std::size_t b = static_cast<std::size_t>(j);
                std::swap(planche[a], planche[b]);
                const bool d = drapeaux[a];
                drapeaux[a] = drapeaux[b];
                drapeaux[b] = d;
            }
        } else if (op == "RETIRE") {
            long long i = -1;
            in >> i;
            if (Existe(i)) {
                Retirer(static_cast<std::size_t>(i));
            }
        } else if (op == "SUPPRIME") {
            for (std::size_t i = planche.size(); i > 0; --i) {
                if (Choisie(i - 1)) {
                    Retirer(i - 1);
                }
            }
            Vider();
        }
    }

    std::string Liste(bool selection) const
    {
        std::string s;
        for (std::size_t i = 0; i < planche.size(); ++i) {
            if (!selection || Choisie(i)) {
                s += " " + planche[i];
            }
        }
        if (s.empty()) {
            s = " AUCUN";
        }
        return s;
    }
};

int main()
{
    Conception c[3];
    c[0].mode = DANS_ITEM;
    c[1].mode = PAR_INDEX;
    c[2].mode = PAR_ID;
    const std::string noms[3] = {"DANS_ITEM", "PAR_INDEX", "PAR_ID"};
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        for (int k = 0; k < 3; ++k) {
            std::istringstream in(ligne);
            std::string op;
            if (in >> op) {
                c[k].Jouer(op, in);
            }
        }
    }
    std::string faux;
    for (int k = 0; k < 3; ++k) {
        const std::string planche = c[k].Liste(false);
        const std::string selection = c[k].Liste(true);
        std::cout << noms[k] << " PLANCHE" << planche << "\n";
        std::cout << noms[k] << " SELECTION" << selection << "\n";
        if (planche != c[0].Liste(false) || selection != c[0].Liste(true)) {
            faux += " " + noms[k];
        }
    }
    if (faux.empty()) {
        faux = " AUCUN";
    }
    std::cout << "FAUX" << faux << "\n";
    return 0;
}