#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

int main()
{
    long long u = 0;
    std::cin >> u;
    std::vector<std::string> ordre;
    std::map<std::string, bool> inclure;
    for (long long i = 0; i < u; ++i) {
        std::string type;
        std::string emploi;
        std::cin >> type >> emploi;
        if (inclure.find(type) == inclure.end()) {
            ordre.push_back(type);
            inclure[type] = false;
        }
        const bool exige = (emploi == "VALEUR" || emploi == "BASE" || emploi == "CORPS" ||
                            emploi == "TAILLE");
        if (exige) {
            inclure[type] = true;
        }
    }
    long long a = 0;
    if (!(std::cin >> a)) {
        a = 0;
    }
    std::set<std::string> inclus;
    for (long long i = 0; i < a; ++i) {
        std::string type;
        if (std::cin >> type) {
            inclus.insert(type);
        }
    }
    long long nbInclure = 0;
    long long nbAnticiper = 0;
    for (const std::string& type : ordre) {
        if (inclure[type]) {
            std::cout << type << " INCLURE\n";
            ++nbInclure;
        } else {
            std::cout << type << " ANTICIPER\n";
            ++nbAnticiper;
        }
    }
    long long retirees = 0;
    for (const std::string& type : inclus) {
        auto it = inclure.find(type);
        if (it != inclure.end() && !it->second) {
            ++retirees;
        }
    }
    std::cout << "INCLURE " << nbInclure << "\n";
    std::cout << "ANTICIPER " << nbAnticiper << "\n";
    std::cout << "INCLUSIONS_RETIREES " << retirees << "\n";
    return 0;
}