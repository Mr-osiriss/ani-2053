#include <iostream>
#include <string>
#include <vector>

int main()
{
    std::string mot;
    long long couts[4] = {0, 0, 0, 0};
    std::cin >> mot;
    for (int i = 0; i < 4; ++i) {
        std::cin >> couts[i];
    }
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    long long chezVous = 0;
    long long enDessous = 0;
    long long total = 0;
    std::vector<std::string> longs;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        std::string k1;
        std::string a;
        std::string k2;
        std::string l;
        std::string k3;
        std::string e;
        std::string k4;
        std::string t;
        if (!(std::cin >> nom >> k1 >> a >> k2 >> l >> k3 >> e >> k4 >> t)) {
            break;
        }
        int questions = 0;
        bool dessous = false;
        if (a == "NON") {
            questions = 1;
            dessous = false;
        } else if (l == "NON") {
            questions = 2;
            dessous = true;
        } else if (e == "ECHOUE") {
            questions = 3;
            dessous = true;
        } else {
            questions = 4;
            dessous = (t == "REPRODUIT");
        }
        long long minutes = 0;
        for (int q = 0; q < questions; ++q) {
            minutes += couts[q];
        }
        total += minutes;
        if (dessous) {
            ++enDessous;
        } else {
            ++chezVous;
        }
        if (minutes > 60) {
            longs.push_back(nom);
        }
        std::cout << nom << (dessous ? " EN_DESSOUS " : " CHEZ_VOUS ");
        std::cout << questions << " " << minutes << "\n";
    }
    std::cout << "CHEZ_VOUS " << chezVous << "\n";
    std::cout << "EN_DESSOUS " << enDessous << "\n";
    std::cout << "MINUTES " << total << "\n";
    std::cout << "PLUS_D_UNE_HEURE";
    if (longs.empty()) {
        std::cout << " AUCUN";
    }
    for (const auto& nom : longs) {
        std::cout << " " << nom;
    }
    std::cout << "\n";
    return 0;
}