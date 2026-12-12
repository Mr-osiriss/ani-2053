#include <algorithm>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

struct Contournement {
    std::string nom;
    long long fois = 0;
    long long premier = 0;
    long long ordre = 0;
};

int main()
{
    std::string mot;
    long long n = 0;
    std::cin >> mot >> n;
    std::vector<Contournement> liste;
    std::map<std::string, std::size_t> index;
    long long horsSeance = 0;
    for (long long i = 0; i < n; ++i) {
        std::string instant;
        std::string nom;
        std::cin >> instant >> nom;
        const std::string::size_type p = instant.find(':');
        long long secondes = 0;
        if (p != std::string::npos) {
            secondes = std::stoll(instant.substr(0, p)) * 60 + std::stoll(instant.substr(p + 1));
        }
        if (secondes > 20 * 60) {
            ++horsSeance;
            continue;
        }
        auto it = index.find(nom);
        if (it == index.end()) {
            Contournement c;
            c.nom = nom;
            c.premier = secondes;
            c.ordre = static_cast<long long>(liste.size());
            index[nom] = liste.size();
            liste.push_back(c);
            it = index.find(nom);
        }
        Contournement& c = liste[it->second];
        ++c.fois;
        if (secondes < c.premier) {
            c.premier = secondes;
        }
    }
    long long m = 0;
    std::cin >> mot >> m;
    std::vector<std::string> dits;
    std::set<std::string> ditSet;
    for (long long i = 0; i < m; ++i) {
        std::string nom;
        std::cin >> nom;
        dits.push_back(nom);
        ditSet.insert(nom);
    }
    std::sort(liste.begin(), liste.end(), [](const Contournement& a, const Contournement& b) {
        if (a.fois != b.fois) {
            return a.fois > b.fois;
        }
        if (a.premier != b.premier) {
            return a.premier < b.premier;
        }
        return a.ordre < b.ordre;
    });
    long long nonDits = 0;
    long long foisNonDites = 0;
    long long foisTotal = 0;
    for (const auto& c : liste) {
        const bool dit = ditSet.count(c.nom) > 0;
        foisTotal += c.fois;
        if (!dit) {
            ++nonDits;
            foisNonDites += c.fois;
        }
        std::cout << c.nom << " " << c.fois << (dit ? " DIT" : " NON_DIT") << "\n";
    }
    long long part = 0;
    if (foisTotal > 0) {
        part = 100 * foisNonDites / foisTotal;
    }
    std::cout << "NON_DITS " << nonDits << "\n";
    std::cout << "PART_NON_DITE " << part << "\n";
    std::cout << "DIT_SANS_VU";
    bool aucun = true;
    for (const auto& nom : dits) {
        if (index.count(nom) == 0) {
            std::cout << " " << nom;
            aucun = false;
        }
    }
    if (aucun) {
        std::cout << " AUCUN";
    }
    std::cout << "\n";
    std::cout << "HORS_SEANCE " << horsSeance << "\n";
    return 0;
}