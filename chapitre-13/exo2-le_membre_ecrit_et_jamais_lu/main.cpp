#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

int main()
{
    std::vector<std::string> declares;
    std::set<std::string> dejaDeclare;
    std::map<std::string, std::string> premiereEcriture;
    std::set<std::string> lus;
    std::vector<std::pair<std::string, std::string>> getters;
    std::set<std::string> appels;
    long long ignores = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream in(ligne);
        std::string lieu;
        std::string genre;
        if (!(in >> lieu >> genre)) {
            continue;
        }
        if (genre == "COMMENTE") {
            ++ignores;
            continue;
        }
        std::string a;
        in >> a;
        if (genre == "DECL") {
            if (dejaDeclare.insert(a).second) {
                declares.push_back(a);
            }
        } else if (genre == "ECRIT") {
            if (premiereEcriture.find(a) == premiereEcriture.end()) {
                premiereEcriture[a] = lieu;
            }
        } else if (genre == "LU") {
            lus.insert(a);
        } else if (genre == "GETTER") {
            std::string membre;
            in >> membre;
            getters.push_back(std::make_pair(a, membre));
        } else if (genre == "APPEL") {
            appels.insert(a);
        }
    }
    for (const auto& g : getters) {
        if (appels.count(g.first) > 0) {
            lus.insert(g.second);
        }
    }
    long long morts = 0;
    for (const auto& m : declares) {
        auto it = premiereEcriture.find(m);
        if (it == premiereEcriture.end()) {
            std::cout << m << " JAMAIS_ECRIT\n";
        } else if (lus.count(m) > 0) {
            std::cout << m << " VIVANT\n";
        } else {
            ++morts;
            std::cout << m << " MORT " << it->second << "\n";
        }
    }
    std::cout << "MORTS " << morts << "\n";
    std::cout << "IGNORES " << ignores << "\n";
    return 0;
}