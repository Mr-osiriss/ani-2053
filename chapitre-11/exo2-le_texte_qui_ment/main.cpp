#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

int main()
{
    long long h = 0;
    std::cin >> h;
    std::vector<std::string> hashes;
    std::vector<std::set<std::string>> etats;
    std::map<std::string, long long> index;
    std::set<std::string> presentes;
    for (long long i = 0; i < h; ++i) {
        std::string hash;
        std::string action;
        long long k = 0;
        std::cin >> hash >> action >> k;
        for (long long j = 0; j < k; ++j) {
            std::string f;
            std::cin >> f;
            if (action == "AJOUTE") {
                presentes.insert(f);
            } else {
                presentes.erase(f);
            }
        }
        index[hash] = static_cast<long long>(hashes.size());
        hashes.push_back(hash);
        etats.push_back(presentes);
    }
    long long a = 0;
    if (!(std::cin >> a)) {
        a = 0;
    }
    long long mensonges = 0;
    const long long dernier = static_cast<long long>(hashes.size()) - 1;
    for (long long i = 0; i < a; ++i) {
        std::string hash;
        std::string etat;
        std::string fonction;
        if (!(std::cin >> hash >> etat >> fonction)) {
            break;
        }
        const long long debut = index.count(hash) > 0 ? index[hash] : 0;
        const bool attendPresente = (etat == "DISPONIBLE");
        long long c = dernier;
        while (c >= debut) {
            const bool presente = etats[static_cast<std::size_t>(c)].count(fonction) > 0;
            if (presente == attendPresente) {
                break;
            }
            --c;
        }
        std::cout << "ANNONCE " << (i + 1);
        if (c == dernier) {
            std::cout << " VRAI\n";
        } else {
            ++mensonges;
            std::cout << " MENT " << hashes[static_cast<std::size_t>(c + 1)] << "\n";
        }
    }
    std::cout << "MENSONGES " << mensonges << "\n";
    return 0;
}
