#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Methode {
    std::string nom;
    bool declaree = false;
    bool modifie = false;
    std::vector<std::size_t> appels;
};

static void Afficher(const std::string& titre, const std::vector<std::string>& liste)
{
    std::cout << titre;
    if (liste.empty()) {
        std::cout << " AUCUN";
    }
    for (std::size_t i = 0; i < liste.size(); ++i) {
        std::cout << " " << liste[i];
    }
    std::cout << "\n";
}

int main()
{
    long long n = 0;
    std::cin >> n;
    std::vector<Methode> m(static_cast<std::size_t>(n));
    std::vector<std::vector<std::string>> nomsAppels(m.size());
    std::map<std::string, std::size_t> index;
    for (std::size_t i = 0; i < m.size(); ++i) {
        std::string declaree;
        int modifie = 0;
        long long k = 0;
        std::cin >> m[i].nom >> declaree >> modifie >> k;
        m[i].declaree = (declaree == "const");
        m[i].modifie = (modifie != 0);
        for (long long j = 0; j < k; ++j) {
            std::string appel;
            std::cin >> appel;
            nomsAppels[i].push_back(appel);
        }
        index[m[i].nom] = i;
    }
    for (std::size_t i = 0; i < m.size(); ++i) {
        for (const std::string& appel : nomsAppels[i]) {
            m[i].appels.push_back(index[appel]);
        }
    }
    std::vector<bool> possible(m.size());
    for (std::size_t i = 0; i < m.size(); ++i) {
        possible[i] = m[i].declaree || !m[i].modifie;
    }
    bool change = true;
    while (change) {
        change = false;
        for (std::size_t i = 0; i < m.size(); ++i) {
            if (!possible[i]) {
                continue;
            }
            for (std::size_t a : m[i].appels) {
                if (!possible[a]) {
                    possible[i] = false;
                    change = true;
                    break;
                }
            }
        }
    }
    std::vector<std::string> pourrait;
    std::vector<std::string> racines;
    std::vector<bool> estConst(m.size());
    for (std::size_t i = 0; i < m.size(); ++i) {
        estConst[i] = m[i].declaree;
    }
    long long restantes = 0;
    for (std::size_t i = 0; i < m.size(); ++i) {
        if (m[i].declaree || !possible[i]) {
            continue;
        }
        pourrait.push_back(m[i].nom);
        ++restantes;
        bool racine = true;
        for (std::size_t a : m[i].appels) {
            if (!m[a].declaree) {
                racine = false;
            }
        }
        if (racine) {
            racines.push_back(m[i].nom);
        }
    }
    long long passes = 0;
    while (restantes > 0) {
        std::vector<std::size_t> lot;
        for (std::size_t i = 0; i < m.size(); ++i) {
            if (estConst[i] || !possible[i]) {
                continue;
            }
            bool pret = true;
            for (std::size_t a : m[i].appels) {
                if (!estConst[a]) {
                    pret = false;
                }
            }
            if (pret) {
                lot.push_back(i);
            }
        }
        if (lot.empty()) {
            break;
        }
        for (std::size_t i : lot) {
            estConst[i] = true;
            --restantes;
        }
        ++passes;
    }
    Afficher("POURRAIT", pourrait);
    Afficher("RACINES", racines);
    std::cout << "PASSES " << passes << "\n";
    return 0;
}