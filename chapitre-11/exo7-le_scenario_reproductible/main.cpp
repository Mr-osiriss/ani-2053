#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Action {
    long long tour = 0;
    long long n = 0;
    int priorite = 0;
    int ordre = 0;
    std::string texte;
};

static std::vector<std::string> Couper(const std::string& s, char sep)
{
    std::vector<std::string> morceaux;
    std::string courant;
    for (char c : s) {
        if (c == sep) {
            morceaux.push_back(courant);
            courant.clear();
        } else {
            courant += c;
        }
    }
    morceaux.push_back(courant);
    return morceaux;
}

static bool Entier(const std::string& s, long long& valeur)
{
    std::size_t i = 0;
    if (!s.empty() && s[0] == '-') {
        i = 1;
    }
    if (i >= s.size() || s.size() - i > 15) {
        return false;
    }
    for (std::size_t j = i; j < s.size(); ++j) {
        if (s[j] < '0' || s[j] > '9') {
            return false;
        }
    }
    valeur = std::stoll(s);
    return true;
}

int main()
{
    std::vector<Action> actions;
    long long ignores = 0;
    long long sortie = 0;
    int ordre = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        if (!ligne.empty() && ligne.back() == '\r') {
            ligne.pop_back();
        }
        const std::string::size_type egal = ligne.find('=');
        if (egal == std::string::npos) {
            continue;
        }
        const std::string nom = ligne.substr(0, egal);
        const std::string valeur = ligne.substr(egal + 1);
        if (nom == "NK_AGENT_SHOT") {
            int gardes = 0;
            for (const auto& m : Couper(valeur, ',')) {
                long long n = 0;
                if (gardes >= 8 || !Entier(m, n)) {
                    ++ignores;
                    continue;
                }
                ++gardes;
                Action a;
                a.n = n;
                a.priorite = 7;
                a.ordre = ordre++;
                a.texte = "CAPTURE";
                actions.push_back(a);
            }
        } else if (nom == "NK_AGENT_EXIT") {
            long long n = 0;
            if (Entier(valeur, n)) {
                sortie = n;
            } else {
                ++ignores;
            }
        } else if (nom == "NK_AGENT_DROP" || nom == "NK_AGENT_CLICK") {
            const bool depot = (nom == "NK_AGENT_DROP");
            int gardes = 0;
            for (const auto& m : Couper(valeur, ';')) {
                const std::vector<std::string> c = Couper(m, ':');
                long long n = 0;
                if (gardes >= 8 || c.size() < (depot ? 4u : 3u) || !Entier(c[0], n)) {
                    ++ignores;
                    continue;
                }
                ++gardes;
                Action a;
                a.n = n;
                a.ordre = ordre++;
                if (depot) {
                    std::string::size_type p = m.find(':');
                    p = m.find(':', p + 1);
                    p = m.find(':', p + 1);
                    a.priorite = 2;
                    a.texte = "DEPOT " + m.substr(p + 1) + " " + c[1] + " " + c[2];
                } else {
                    a.priorite = 3;
                    a.texte = "CLIC " + c[1] + " " + c[2];
                }
                actions.push_back(a);
            }
        } else {
            std::size_t champs = 0;
            int priorite = 0;
            std::string mot;
            if (nom == "NK_AGENT_PAN") {
                champs = 3;
                priorite = 0;
                mot = "PAN";
            } else if (nom == "NK_AGENT_ZOOM") {
                champs = 4;
                priorite = 1;
                mot = "ZOOM";
            } else if (nom == "NK_AGENT_MOVE") {
                champs = 3;
                priorite = 4;
                mot = "MOVE";
            } else if (nom == "NK_AGENT_PACK") {
                champs = 1;
                priorite = 5;
                mot = "RANGE";
            } else if (nom == "NK_AGENT_GRID") {
                champs = 2;
                priorite = 6;
                mot = "GRILLE";
            } else {
                continue;
            }
            const std::vector<std::string> c = Couper(valeur, ':');
            long long n = 0;
            if (c.size() < champs || !Entier(c[0], n)) {
                ++ignores;
                continue;
            }
            Action a;
            a.n = n;
            a.priorite = priorite;
            a.ordre = ordre++;
            a.texte = mot;
            for (std::size_t i = 1; i < champs; ++i) {
                a.texte += " " + c[i];
            }
            actions.push_back(a);
        }
    }
    std::vector<Action> lieu;
    long long jamais = 0;
    for (auto a : actions) {
        const bool capture = (a.priorite == 7);
        a.tour = capture ? a.n - 1 : a.n;
        bool aLieu = a.n > 0;
        if (aLieu && sortie > 0 && a.tour > sortie - 1) {
            aLieu = false;
        }
        if (aLieu) {
            lieu.push_back(a);
        } else {
            ++jamais;
        }
    }
    std::stable_sort(lieu.begin(), lieu.end(), [](const Action& x, const Action& y) {
        if (x.tour != y.tour) {
            return x.tour < y.tour;
        }
        if (x.priorite != y.priorite) {
            return x.priorite < y.priorite;
        }
        return x.ordre < y.ordre;
    });
    for (const auto& a : lieu) {
        std::cout << "TOUR " << a.tour << " " << a.texte << "\n";
    }
    if (sortie > 0) {
        std::cout << "ARRET " << (sortie - 1) << "\n";
    } else {
        std::cout << "SANS_ARRET\n";
    }
    std::cout << "JAMAIS " << jamais << "\n";
    std::cout << "IGNORES " << ignores << "\n";
    return 0;
}