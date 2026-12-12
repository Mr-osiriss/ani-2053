#include <iostream>
#include <string>
#include <vector>

int main()
{
    const char* verdicts[4] = {"MAINTENANT", "DECOUPER", "EN_PASSANT", "JAMAIS"};
    std::vector<std::string> groupes[4];
    long long offerts = 0, manques = 0, dettes = 0, ecartes = 0;
    long long n = 0;
    if (!(std::cin >> n)) n = 0;
    for (long long i = 0; i < n; ++i) {
        std::string genre, nom;
        if (!(std::cin >> genre >> nom)) break;
        if (genre == "QUESTION") {
            std::string reponse, valeur, cout_;
            std::cin >> reponse >> valeur >> cout_;
            if (reponse == "OUI") {
                ++offerts;
            } else {
                ++manques;
                int v = (valeur == "FORTE" ? 0 : 2) + (cout_ == "FAIBLE" ? 0 : 1);
                groupes[v].push_back(nom);
            }
        } else if (genre == "DETTE") {
            ++dettes;
        } else {
            ++ecartes;
        }
    }
    for (int v = 0; v < 4; ++v)
        for (const auto& nom : groupes[v]) std::cout << nom << " " << verdicts[v] << "\n";
    std::string liste;
    if (manques == 0) liste = "VIDE";
    else if (manques >= 3 && groupes[3].empty()) liste = "SANS_REFUS";
    else liste = "DECIDEE";
    std::cout << "OFFERTS " << offerts << "\n"
              << "MANQUES " << manques << "\n"
              << "DETTES " << dettes << "\n"
              << "ECARTES " << ecartes << "\n"
              << "LISTE " << liste << "\n";
    return 0;
}