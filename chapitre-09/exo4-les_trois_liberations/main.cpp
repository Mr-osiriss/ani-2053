#include <iostream>
#include <string>
#include <vector>

static bool Liberer(std::vector<bool>& liberee, long long texture, long long fois)
{
    for (long long f = 0; f < fois; ++f) {
        if (liberee[static_cast<std::size_t>(texture)]) {
            return false;
        }
        liberee[static_cast<std::size_t>(texture)] = true;
    }
    return true;
}

static bool ToutLiberer(std::vector<bool>& liberee, std::vector<long long>& tableau,
                        long long fois, long long& fautive)
{
    for (std::size_t i = 0; i < tableau.size(); ++i) {
        if (!Liberer(liberee, tableau[i], fois)) {
            fautive = tableau[i];
            return false;
        }
    }
    tableau.clear();
    return true;
}

int main()
{
    long long s = 1;
    long long v = 1;
    long long f = 1;
    std::cin >> s >> v >> f;
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    std::vector<long long> tableau;
    std::vector<bool> liberee(1, false);
    long long creees = 0;
    for (long long k = 1; k <= n; ++k) {
        std::string op;
        std::cin >> op;
        if (op == "AJOUTE") {
            ++creees;
            tableau.push_back(creees);
            liberee.push_back(false);
        } else if (op == "SUPPRIME") {
            long long i = 0;
            std::cin >> i;
            const long long texture = tableau[static_cast<std::size_t>(i)];
            if (!Liberer(liberee, texture, s)) {
                std::cout << "PLANTAGE " << k << " TEXTURE " << texture << "\n";
                return 0;
            }
            tableau.erase(tableau.begin() + i);
        } else if (op == "VIDE") {
            long long fautive = 0;
            if (!ToutLiberer(liberee, tableau, v, fautive)) {
                std::cout << "PLANTAGE " << k << " TEXTURE " << fautive << "\n";
                return 0;
            }
        }
    }
    long long fautive = 0;
    if (!ToutLiberer(liberee, tableau, f, fautive)) {
        std::cout << "PLANTAGE FIN TEXTURE " << fautive << "\n";
        return 0;
    }
    std::string perdues;
    long long fuites = 0;
    for (long long t = 1; t <= creees; ++t) {
        if (!liberee[static_cast<std::size_t>(t)]) {
            ++fuites;
            perdues += " " + std::to_string(t);
        }
    }
    if (perdues.empty()) {
        perdues = " AUCUN";
    }
    std::cout << "CREEES " << creees << "\n";
    std::cout << "FUITES " << fuites << "\n";
    std::cout << "PERDUES" << perdues << "\n";
    return 0;
}