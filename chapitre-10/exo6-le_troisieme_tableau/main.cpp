#include <iostream>
#include <sstream>
#include <string>
#include <vector>

typedef std::vector<std::string> Tableau;

static void LireCites(bool& textures, bool& sources)
{
    std::string ligne;
    std::getline(std::cin, ligne);
    std::istringstream in(ligne);
    std::string mot;
    in >> mot;
    textures = false;
    sources = false;
    while (in >> mot) {
        if (mot == "textures") {
            textures = true;
        } else if (mot == "sources") {
            sources = true;
        }
    }
}

static void Echanger(Tableau& t, std::size_t a, std::size_t b)
{
    if (a < t.size() && b < t.size()) {
        std::swap(t[a], t[b]);
    }
}

static std::string Case(const Tableau& t, std::size_t i)
{
    if (i < t.size()) {
        return t[i];
    }
    return "-";
}

int main()
{
    bool cite[3][3] = {};
    for (int op = 0; op < 3; ++op) {
        cite[op][0] = true;
        LireCites(cite[op][1], cite[op][2]);
    }
    Tableau tableaux[3];
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    for (long long k = 0; k < n; ++k) {
        std::string op;
        std::cin >> op;
        if (op == "AJOUTE") {
            std::string nom;
            std::cin >> nom;
            for (int t = 0; t < 3; ++t) {
                if (cite[0][t]) {
                    tableaux[t].push_back(nom);
                }
            }
        } else if (op == "SUPPRIME") {
            long long c = 0;
            std::cin >> c;
            std::vector<std::size_t> index;
            for (long long j = 0; j < c; ++j) {
                std::size_t i = 0;
                std::cin >> i;
                index.push_back(i);
            }
            for (int t = 0; t < 3; ++t) {
                if (!cite[1][t]) {
                    continue;
                }
                for (std::size_t j = index.size(); j > 0; --j) {
                    const std::size_t i = index[j - 1];
                    if (i < tableaux[t].size()) {
                        tableaux[t].erase(tableaux[t].begin() + static_cast<long>(i));
                    }
                }
            }
        } else if (op == "MONTE" || op == "DESCEND") {
            long long i = 0;
            std::cin >> i;
            const long long v = (op == "MONTE") ? i + 1 : i - 1;
            const long long taille = static_cast<long long>(tableaux[0].size());
            if (v < 0 || v >= taille || i < 0 || i >= taille) {
                continue;
            }
            for (int t = 0; t < 3; ++t) {
                if (cite[2][t]) {
                    Echanger(tableaux[t], static_cast<std::size_t>(i),
                             static_cast<std::size_t>(v));
                }
            }
        }
    }
    std::size_t l = 0;
    for (int t = 0; t < 3; ++t) {
        if (tableaux[t].size() > l) {
            l = tableaux[t].size();
        }
    }
    long long decales = 0;
    for (std::size_t i = 0; i < l; ++i) {
        const std::string m = Case(tableaux[0], i);
        const std::string x = Case(tableaux[1], i);
        const std::string s = Case(tableaux[2], i);
        if (m == "-" || m != x || m != s) {
            ++decales;
        }
        std::cout << i << " " << m << " " << x << " " << s << "\n";
    }
    std::cout << "DECALES " << decales << "\n";
    return 0;
}