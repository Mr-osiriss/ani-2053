#include <iostream>
#include <map>
#include <string>
#include <vector>

static bool Finit(const std::string& s, const std::string& fin)
{
    return s.size() >= fin.size() && s.compare(s.size() - fin.size(), fin.size(), fin) == 0;
}

static long long Recompiler(std::size_t f, const std::vector<std::vector<std::size_t>>& inclusPar,
                            const std::vector<bool>& estCpp)
{
    std::vector<bool> vu(estCpp.size(), false);
    std::vector<std::size_t> pile;
    pile.push_back(f);
    vu[f] = true;
    long long total = 0;
    while (!pile.empty()) {
        const std::size_t x = pile.back();
        pile.pop_back();
        if (estCpp[x]) {
            ++total;
        }
        for (std::size_t y : inclusPar[x]) {
            if (!vu[y]) {
                vu[y] = true;
                pile.push_back(y);
            }
        }
    }
    return total;
}

int main()
{
    long long n = 0;
    std::cin >> n;
    std::vector<std::string> noms;
    std::vector<std::vector<std::string>> inclusions;
    std::map<std::string, std::size_t> index;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long k = 0;
        std::cin >> nom >> k;
        std::vector<std::string> liste;
        for (long long j = 0; j < k; ++j) {
            std::string inc;
            std::cin >> inc;
            liste.push_back(inc);
        }
        index[nom] = noms.size();
        noms.push_back(nom);
        inclusions.push_back(liste);
    }
    std::vector<std::vector<std::size_t>> inclusPar(noms.size());
    std::vector<bool> estCpp(noms.size());
    for (std::size_t i = 0; i < noms.size(); ++i) {
        estCpp[i] = Finit(noms[i], ".cpp");
        for (const std::string& inc : inclusions[i]) {
            auto it = index.find(inc);
            if (it != index.end()) {
                inclusPar[it->second].push_back(i);
            }
        }
    }
    long long q = 0;
    std::cin >> q;
    for (long long i = 0; i < q; ++i) {
        std::string nom;
        std::cin >> nom;
        long long r = 0;
        auto it = index.find(nom);
        if (it != index.end()) {
            r = Recompiler(it->second, inclusPar, estCpp);
        }
        std::cout << nom << " " << r << "\n";
    }
    bool trouve = false;
    std::size_t meilleur = 0;
    long long poids = -1;
    for (std::size_t i = 0; i < noms.size(); ++i) {
        if (!Finit(noms[i], ".h")) {
            continue;
        }
        const long long r = Recompiler(i, inclusPar, estCpp);
        if (r > poids) {
            poids = r;
            meilleur = i;
            trouve = true;
        }
    }
    if (trouve) {
        std::cout << "PLUS_LOURD " << noms[meilleur] << " " << poids << "\n";
    } else {
        std::cout << "PLUS_LOURD AUCUN\n";
    }
    return 0;
}