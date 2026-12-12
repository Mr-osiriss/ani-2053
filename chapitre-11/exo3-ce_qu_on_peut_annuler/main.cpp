#include <iostream>
#include <sstream>
#include <string>
#include <vector>

int main()
{
    std::vector<std::string> pile;
    std::vector<long long> traits;
    long long numero = 0;
    long long annule = 0;
    long long justes = 0;
    long long riens = 0;
    long long trahis = 0;
    long long operations = 0;
    long long annulables = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream in(ligne);
        std::string op;
        if (!(in >> op)) {
            continue;
        }
        if (op != "ANNULE") {
            ++operations;
            std::string texte = op;
            if (op == "TRAIT") {
                ++numero;
                ++annulables;
                traits.push_back(numero);
                texte = "TRAIT " + std::to_string(numero);
            } else if (op == "EFFACE") {
                traits.clear();
            } else if (op != "RANGE") {
                std::string nom;
                in >> nom;
                texte += " " + nom;
            }
            pile.push_back(texte);
            continue;
        }
        ++annule;
        std::string attendu = "AUCUNE";
        if (!pile.empty()) {
            attendu = pile.back();
            pile.pop_back();
        }
        std::string obtenu = "RIEN";
        if (!traits.empty()) {
            obtenu = "TRAIT " + std::to_string(traits.back());
            traits.pop_back();
        }
        std::string verdict;
        if (obtenu == attendu || (attendu == "AUCUNE" && obtenu == "RIEN")) {
            verdict = "JUSTE";
            ++justes;
        } else if (obtenu == "RIEN") {
            verdict = "RIEN";
            ++riens;
        } else {
            verdict = "TRAHI";
            ++trahis;
        }
        std::cout << "ANNULE " << annule << " ATTENDU " << attendu;
        std::cout << " OBTENU " << obtenu << " " << verdict << "\n";
    }
    std::cout << "JUSTES " << justes << "\n";
    std::cout << "RIENS " << riens << "\n";
    std::cout << "TRAHIS " << trahis << "\n";
    std::cout << "ANNULABLES " << annulables << " SUR " << operations << "\n";
    return 0;
}