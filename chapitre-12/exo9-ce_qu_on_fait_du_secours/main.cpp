#include <iostream>
#include <sstream>
#include <string>

int main()
{
    long long proposes = 0;
    long long effaces = 0;
    long long lecture = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream in(ligne);
        std::string nom;
        std::string mot;
        std::string doc;
        std::string secours;
        std::string verrou;
        if (!(in >> nom >> mot >> doc >> mot >> secours >> mot >> verrou)) {
            continue;
        }
        std::string action;
        if (verrou == "PRIS") {
            action = "LECTURE_SEULE";
            ++lecture;
        } else if (secours == "-") {
            action = (doc == "-") ? "PLANCHE_VIDE" : "OUVRIR_DOCUMENT";
        } else if (doc == "-") {
            action = "PROPOSER SANS_NOM";
            ++proposes;
        } else {
            const long long d = std::stoll(doc);
            const long long b = std::stoll(secours);
            if (b <= d) {
                action = "EFFACER_SECOURS";
                ++effaces;
            } else {
                const long long avance = b - d;
                const long long secondes = avance % 60;
                action = "PROPOSER " + std::to_string(avance / 60) + ":";
                if (secondes < 10) {
                    action += "0";
                }
                action += std::to_string(secondes);
                ++proposes;
            }
        }
        std::cout << nom << " " << action << "\n";
    }
    std::cout << "PROPOSES " << proposes << "\n";
    std::cout << "EFFACES " << effaces << "\n";
    std::cout << "LECTURE_SEULE " << lecture << "\n";
    return 0;
}