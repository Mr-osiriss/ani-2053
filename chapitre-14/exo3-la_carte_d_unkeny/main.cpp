#include <iostream>
#include <map>
#include <string>

int main()
{
    std::map<std::string, long long> dossiers;
    long long racine = 0, fichiers = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        while (!ligne.empty() && (ligne.back() == '\r' || ligne.back() == ' ' || ligne.back() == '\t'))
            ligne.pop_back();
        std::string::size_type debut = ligne.find_first_not_of(" \t");
        if (debut == std::string::npos) continue;
        ligne = ligne.substr(debut);
        ++fichiers;
        std::string::size_type p = ligne.find('/');
        if (p == std::string::npos) ++racine;
        else ++dossiers[ligne.substr(0, p)];
    }
    std::string deborde = "AUCUN";
    if (dossiers.size() >= 2) {
        std::string tete;
        long long max = -1, second = -1;
        for (const auto& d : dossiers) {
            if (d.second > max) { second = max; max = d.second; tete = d.first; }
            else if (d.second > second) second = d.second;
        }
        if (max >= 6 && max >= 3 * second) deborde = tete;
    }
    for (const auto& d : dossiers) std::cout << d.first << " " << d.second << "\n";
    std::cout << "RACINE " << racine << "\n"
              << "DOSSIERS " << dossiers.size() << "\n"
              << "FICHIERS " << fichiers << "\n"
              << "DEBORDE " << deborde << "\n";
    return 0;
}