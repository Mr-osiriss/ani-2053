#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Ligne {
    std::string auteur;
    std::vector<long long> deps;
    std::string texte;
};

int main()
{
    std::string entete;
    std::getline(std::cin, entete);
    std::istringstream ent(entete);
    std::string mot;
    long long r = 0;
    ent >> mot >> r;
    std::vector<long long> defaut;
    for (long long i = 0; i < r; ++i) {
        long long l = 0;
        ent >> l;
        defaut.push_back(l);
    }
    long long n = 0;
    std::string sn;
    std::getline(std::cin, sn);
    std::istringstream(sn) >> n;
    std::vector<Ligne> lignes(static_cast<std::size_t>(n + 1));
    for (long long i = 1; i <= n; ++i) {
        std::string brut;
        if (!std::getline(std::cin, brut)) {
            break;
        }
        if (!brut.empty() && brut.back() == '\r') {
            brut.pop_back();
        }
        std::istringstream in(brut);
        long long k = 0;
        long long d = 0;
        Ligne& li = lignes[static_cast<std::size_t>(i)];
        in >> k >> li.auteur >> d;
        for (long long j = 0; j < d; ++j) {
            long long dep = 0;
            in >> dep;
            li.deps.push_back(dep);
        }
        in >> std::ws;
        std::getline(in, li.texte);
    }
    std::vector<bool> garde(static_cast<std::size_t>(n + 1), true);
    long long essais = 0;
    long long refus = 0;
    std::vector<long long> decisives;
    for (long long k = n; k >= 1; --k) {
        ++essais;
        garde[static_cast<std::size_t>(k)] = false;
        bool compile = true;
        for (long long i = 1; i <= n && compile; ++i) {
            if (!garde[static_cast<std::size_t>(i)]) {
                continue;
            }
            for (long long dep : lignes[static_cast<std::size_t>(i)].deps) {
                if (dep >= 1 && dep <= n && !garde[static_cast<std::size_t>(dep)]) {
                    compile = false;
                }
            }
        }
        if (!compile) {
            ++refus;
            garde[static_cast<std::size_t>(k)] = true;
            continue;
        }
        bool defautPresent = true;
        for (long long l : defaut) {
            if (l < 1 || l > n || !garde[static_cast<std::size_t>(l)]) {
                defautPresent = false;
            }
        }
        if (!defautPresent) {
            decisives.push_back(k);
            garde[static_cast<std::size_t>(k)] = true;
        }
    }
    long long gardees = 0;
    for (long long i = 1; i <= n; ++i) {
        if (garde[static_cast<std::size_t>(i)]) {
            ++gardees;
            std::cout << i << " " << lignes[static_cast<std::size_t>(i)].texte << "\n";
        }
    }
    std::cout << "LIGNES " << gardees << "\n";
    std::cout << "ESSAIS " << essais << "\n";
    std::cout << "REFUS " << refus << "\n";
    std::cout << "DECISIVES";
    long long regarder = -1;
    for (auto it = decisives.rbegin(); it != decisives.rend(); ++it) {
        std::cout << " " << *it;
        if (regarder < 0 && lignes[static_cast<std::size_t>(*it)].auteur == "APP") {
            regarder = *it;
        }
    }
    std::cout << "\n";
    if (regarder >= 0) {
        std::cout << "VERDICT REGARDEZ_LIGNE " << regarder << "\n";
    } else {
        std::cout << "VERDICT TEMOIN_A_ENVOYER\n";
    }
    return 0;
}