#include <iostream>
#include <sstream>
#include <string>

static std::string Format(long long secondes)
{
    std::string s = std::to_string(secondes / 60) + ":";
    if (secondes % 60 < 10) {
        s += "0";
    }
    return s + std::to_string(secondes % 60);
}

int main()
{
    bool enCours = false;
    std::string nom;
    long long minimum = 0;
    long long parJour = 0;
    long long debut = 0;
    long long gestes = 0;
    long long attente = 0;
    long long total = 0;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream in(ligne);
        long long t = 0;
        std::string quoi;
        if (!(in >> t >> quoi)) {
            continue;
        }
        if (quoi == "DEBUT") {
            in >> nom >> minimum >> parJour;
            enCours = true;
            debut = t;
            gestes = 0;
            attente = 0;
            continue;
        }
        if (!enCours) {
            continue;
        }
        if (quoi == "FIN") {
            const long long enTrop = gestes > minimum ? gestes - minimum : 0;
            const long long jour = attente * parJour / 1000;
            total += jour;
            std::cout << nom << " GESTES " << gestes << " EN_TROP " << enTrop;
            std::cout << " DUREE " << (t - debut) << " ATTENTE " << attente;
            std::cout << " JOUR " << Format(jour) << "\n";
            enCours = false;
        } else if (quoi == "ATTENTE") {
            long long d = 0;
            in >> d;
            attente += d;
        } else if (quoi == "CLIC" || quoi == "TOUCHE" || quoi == "MOLETTE" || quoi == "GLISSE") {
            ++gestes;
        }
    }
    if (enCours) {
        std::cout << nom << " INACHEVEE\n";
    }
    std::cout << "TOTAL_JOUR " << Format(total) << "\n";
    return 0;
}