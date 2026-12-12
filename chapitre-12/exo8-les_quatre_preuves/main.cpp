#include <iostream>
#include <string>
#include <vector>

int main()
{
    std::string mot;
    long long avant = 0;
    long long apres = 0;
    long long total = 0;
    long long echecs = 0;
    long long h = 0;
    long long w = 0;
    std::cin >> mot >> avant >> apres;
    std::cin >> mot >> total >> echecs;
    std::cin >> mot >> h >> w;
    std::vector<std::string> capAvant(static_cast<std::size_t>(h));
    std::vector<std::string> capApres(static_cast<std::size_t>(h));
    for (auto& l : capAvant) {
        std::cin >> l;
    }
    for (auto& l : capApres) {
        std::cin >> l;
    }
    std::string usage;
    std::cin >> mot >> usage;

    const std::string noms[4] = {"COMPILATION", "TESTS", "CAPTURES", "USAGE"};
    const long long couts[4] = {30, 60, 180, 600};
    std::string resultats[4];
    bool reussi[4] = {true, true, true, true};

    if (apres <= avant) {
        resultats[0] = "OK";
    } else {
        resultats[0] = "ECHEC +" + std::to_string(apres - avant);
        reussi[0] = false;
    }

    if (total == 0) {
        resultats[1] = "ECHEC AUCUN_TEST";
        reussi[1] = false;
    } else if (echecs > 0) {
        resultats[1] = "ECHEC " + std::to_string(echecs);
        reussi[1] = false;
    } else {
        resultats[1] = "OK " + std::to_string(total);
    }

    long long diff = 0;
    long long premLigne = 0;
    long long premCol = 0;
    for (long long y = 0; y < h; ++y) {
        const std::string& a = capAvant[static_cast<std::size_t>(y)];
        const std::string& b = capApres[static_cast<std::size_t>(y)];
        for (long long x = 0; x < w; ++x) {
            const std::size_t i = static_cast<std::size_t>(x);
            const char ca = i < a.size() ? a[i] : '\0';
            const char cb = i < b.size() ? b[i] : '\0';
            if (ca != cb) {
                if (diff == 0) {
                    premLigne = y + 1;
                    premCol = x + 1;
                }
                ++diff;
            }
        }
    }
    if (diff == 0) {
        resultats[2] = "OK";
    } else {
        resultats[2] = "ECHEC " + std::to_string(diff) + " " + std::to_string(premLigne);
        resultats[2] += " " + std::to_string(premCol);
        reussi[2] = false;
    }

    if (usage == "RAS") {
        resultats[3] = "OK";
    } else {
        resultats[3] = "ECHEC";
        reussi[3] = false;
    }

    long long coutTotal = 0;
    int tombee = 0;
    for (int k = 0; k < 4; ++k) {
        if (tombee != 0) {
            std::cout << (k + 1) << " " << noms[k] << " NON_JOUEE\n";
            continue;
        }
        coutTotal += couts[k];
        std::cout << (k + 1) << " " << noms[k] << " " << resultats[k] << "\n";
        if (!reussi[k]) {
            tombee = k + 1;
        }
    }
    std::cout << "COUT " << coutTotal << "\n";
    if (tombee == 0) {
        std::cout << "VERDICT RIEN_CASSE\n";
    } else {
        std::cout << "VERDICT CASSE " << tombee << "\n";
    }
    return 0;
}