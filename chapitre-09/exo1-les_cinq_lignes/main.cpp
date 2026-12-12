#include <iostream>
#include <string>

static std::string SansEspaces(const std::string& s)
{
    std::string r;
    for (char c : s) {
        if (c != ' ' && c != '\t' && c != '\r' && c != '\n') {
            r += c;
        }
    }
    return r;
}

static bool Commence(const std::string& s, const std::string& debut)
{
    return s.compare(0, debut.size(), debut) == 0;
}

static bool Finit(const std::string& s, const std::string& fin)
{
    return s.size() >= fin.size() && s.compare(s.size() - fin.size(), fin.size(), fin) == 0;
}

static bool CopieSimple(const std::string& s, const std::string& debut)
{
    return Commence(s, debut) && (s.size() == debut.size() || s[debut.size()] != '&');
}

int main()
{
    std::string ligne;
    std::getline(std::cin, ligne);
    const std::string c = SansEspaces(ligne);
    const std::string noms[5] = {"DESTRUCTEUR", "COPIE", "AFFECTATION_COPIE", "DEPLACEMENT",
                                 "AFFECTATION_DEPLACEMENT"};
    std::string etats[5] = {"ABSENT", "ABSENT", "ABSENT", "ABSENT", "ABSENT"};
    while (std::getline(std::cin, ligne)) {
        const std::string::size_type p = ligne.find("//");
        if (p != std::string::npos) {
            ligne = ligne.substr(0, p);
        }
        const std::string s = SansEspaces(ligne);
        if (s.empty()) {
            continue;
        }
        int membre = -1;
        if (s.find("~" + c + "(") != std::string::npos) {
            membre = 0;
        } else if (CopieSimple(s, c + "(const" + c + "&")) {
            membre = 1;
        } else if (CopieSimple(s, c + "&operator=(const" + c + "&")) {
            membre = 2;
        } else if (Commence(s, c + "(" + c + "&&")) {
            membre = 3;
        } else if (Commence(s, c + "&operator=(" + c + "&&")) {
            membre = 4;
        }
        if (membre < 0) {
            continue;
        }
        if (Finit(s, "=delete;")) {
            etats[membre] = "SUPPRIME";
        } else if (Finit(s, "=default;")) {
            etats[membre] = "DEFAUT";
        } else {
            etats[membre] = "ECRIT";
        }
    }
    bool declare[5];
    int total = 0;
    for (int i = 0; i < 5; ++i) {
        declare[i] = (etats[i] != "ABSENT");
        if (declare[i]) {
            ++total;
        }
        std::cout << noms[i] << " " << etats[i] << "\n";
    }
    const bool deplacement = declare[3] || declare[4];
    if (total == 0) {
        std::cout << "REGLE ZERO\n";
    } else if (total == 5) {
        std::cout << "REGLE CINQ\n";
    } else if (declare[0] && declare[1] && declare[2] && !deplacement) {
        std::cout << "REGLE TROIS\n";
    } else {
        std::cout << "REGLE INCOMPLETE\n";
        const int limite = deplacement ? 5 : 3;
        for (int i = 0; i < limite; ++i) {
            if (!declare[i]) {
                std::cout << "MANQUE " << noms[i] << "\n";
            }
        }
    }
    const bool possede = (etats[0] == "ECRIT");
    const bool deplace = (etats[3] == "ECRIT" || etats[3] == "DEFAUT");
    const bool unique = (etats[1] == "SUPPRIME" && deplace);
    std::cout << "POSSEDE " << (possede ? "OUI" : "NON") << "\n";
    std::cout << "UNIQUE " << (unique ? "OUI" : "NON") << "\n";
    return 0;
}