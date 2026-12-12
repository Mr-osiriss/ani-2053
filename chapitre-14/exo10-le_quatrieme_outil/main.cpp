#include <iostream>
#include <string>
#include <vector>

int main()
{
    const std::string pas[4] = {"MESURE", "CARTE", "LISTE", "PROPOSITION"};
    std::vector<long long> minutes;
    std::vector<std::string> actions;
    long long m = 0;
    std::string action;
    while (std::cin >> m >> action) {
        minutes.push_back(m);
        actions.push_back(action);
        if (action == "FIN") break;
    }
    long long durees[5] = {0, 0, 0, 0, 0};
    long long premiere[4] = {-1, -1, -1, -1};
    long long sourceAvant = 0;
    bool carteVue = false;
    for (std::size_t i = 0; i + 1 < actions.size(); ++i) {
        long long d = minutes[i + 1] - minutes[i];
        if (actions[i] == "SOURCE") {
            durees[4] += d;
            if (!carteVue) sourceAvant += d;
            continue;
        }
        for (int k = 0; k < 4; ++k) {
            if (actions[i] == pas[k]) {
                durees[k] += d;
                if (premiere[k] < 0) premiere[k] = static_cast<long long>(i);
                if (k == 1) carteVue = true;
            }
        }
    }
    int livrables = 0;
    for (int k = 0; k < 4; ++k)
        if (premiere[k] >= 0) ++livrables;
    long long temps = minutes.empty() ? 0 : minutes.back() - minutes.front();
    std::string verdict;
    if (livrables < 4) verdict = "INCOMPLET";
    else if (!(premiere[0] < premiere[1] && premiere[1] < premiere[2] && premiere[2] < premiere[3])) verdict = "DESORDRE";
    else if (sourceAvant > 0) verdict = "SOURCE_TROP_TOT";
    else if (temps > 120) verdict = "HORS_TEMPS";
    else verdict = "METHODE_TENUE";
    for (int k = 0; k < 4; ++k) std::cout << pas[k] << " " << durees[k] << "\n";
    std::cout << "SOURCE " << durees[4] << "\n"
              << "SOURCE_AVANT_CARTE " << sourceAvant << "\n"
              << "LIVRABLES " << livrables << "\n"
              << "TEMPS " << temps << "\n"
              << "VERDICT " << verdict << "\n";
    return 0;
}