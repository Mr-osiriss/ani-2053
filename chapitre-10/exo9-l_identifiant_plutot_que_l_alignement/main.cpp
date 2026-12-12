#include <iostream>
#include <string>
#include <utility>
#include <vector>

int main()
{
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    std::vector<long long> planche;
    long long prochain = 1;
    long long occasions = 0;
    long long repercutes = 0;
    long long recherches = 0;
    for (long long k = 0; k < n; ++k) {
        std::string op;
        if (!(std::cin >> op)) {
            break;
        }
        if (op == "AJOUTE") {
            planche.push_back(prochain);
            ++prochain;
        } else if (op == "SUPPRIME") {
            long long c = 0;
            std::cin >> c;
            std::vector<long long> index;
            for (long long j = 0; j < c; ++j) {
                long long i = 0;
                std::cin >> i;
                index.push_back(i);
            }
            for (std::size_t j = index.size(); j > 0; --j) {
                const long long i = index[j - 1];
                if (i >= 0 && i < static_cast<long long>(planche.size())) {
                    planche.erase(planche.begin() + i);
                }
            }
            ++occasions;
            repercutes += 2 * c;
        } else if (op == "MONTE" || op == "DESCEND") {
            long long i = 0;
            std::cin >> i;
            const long long v = (op == "MONTE") ? i + 1 : i - 1;
            const long long taille = static_cast<long long>(planche.size());
            if (i < 0 || i >= taille || v < 0 || v >= taille) {
                continue;
            }
            std::swap(planche[static_cast<std::size_t>(i)], planche[static_cast<std::size_t>(v)]);
            ++occasions;
            repercutes += 2;
        } else if (op == "DESSINE") {
            recherches += static_cast<long long>(planche.size());
        }
    }
    std::cout << "ORDRE";
    if (planche.empty()) {
        std::cout << " AUCUN";
    }
    for (std::size_t i = 0; i < planche.size(); ++i) {
        std::cout << " " << planche[i];
    }
    std::cout << "\n";
    std::cout << "OCCASIONS " << occasions << "\n";
    std::cout << "REPERCUTES " << repercutes << "\n";
    std::cout << "RECHERCHES " << recherches << "\n";
    return 0;
}