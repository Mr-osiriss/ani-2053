#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <vector>

struct Composant {
    std::set<std::string> fautes;
    long long intervalle = 60;
    long long ecoule = 0;
    bool change = false;

    bool a(const std::string& f) const
    {
        return fautes.count(f) > 0;
    }

    void Touch()
    {
        change = true;
        if (a("DEPUIS_MODIF")) {
            ecoule = 0;
        }
    }

    bool Tick(long long d)
    {
        if (a("ZERO_IGNORE") && d <= 0) {
            return false;
        }
        if (d > 0 || a("NEGATIF_COMPTE")) {
            ecoule += d;
        }
        if (!change && !a("SANS_SALETE")) {
            return false;
        }
        if (a("STRICT")) {
            return ecoule > intervalle;
        }
        return ecoule >= intervalle;
    }

    void Saved()
    {
        if (!a("SAVED_GARDE_SALETE")) {
            change = false;
        }
        if (!a("SAVED_GARDE_TEMPS")) {
            ecoule = 0;
        }
    }

    std::string Secours(const std::string& doc) const
    {
        if (a("SECOURS_FIXE")) {
            return "secours.nkref.auto";
        }
        if (a("SECOURS_EST_DOC")) {
            return doc;
        }
        if (doc.empty()) {
            if (a("SANS_NOM_VIDE")) {
                return "";
            }
            return "planche-sans-nom.nkref.auto";
        }
        return doc + ".auto";
    }
};

static bool JamaisVrai(Composant& c, long long k)
{
    bool ok = true;
    for (long long i = 0; i < k; ++i) {
        if (c.Tick(1)) {
            ok = false;
        }
    }
    return ok;
}

static std::vector<int> Tester(const std::set<std::string>& fautes)
{
    std::vector<int> rates;
    Composant base;
    base.fautes = fautes;
    Composant c1 = base;
    if (!JamaisVrai(c1, 3600)) {
        rates.push_back(1);
    }
    Composant c2 = base;
    c2.Touch();
    if (!JamaisVrai(c2, 59)) {
        rates.push_back(2);
    }
    if (!c2.Tick(1)) {
        rates.push_back(3);
    }
    Composant c4 = base;
    c4.Touch();
    JamaisVrai(c4, 60);
    c4.Saved();
    if (!JamaisVrai(c4, 120)) {
        rates.push_back(4);
    }
    c4.Touch();
    if (!c4.Tick(0)) {
        rates.push_back(5);
    }
    Composant c6 = base;
    c6.intervalle = 10;
    c6.Touch();
    c6.Saved();
    if (!JamaisVrai(c6, 100)) {
        rates.push_back(6);
    }
    const std::string doc = "D:/planches/personnages.nkref";
    const std::string s = base.Secours(doc);
    if (s == doc) {
        rates.push_back(7);
    }
    if (s.compare(0, doc.size(), doc) != 0) {
        rates.push_back(8);
    }
    if (base.Secours("").empty()) {
        rates.push_back(9);
    }
    return rates;
}

int main()
{
    long long detectes = 0;
    long long nonDetectes = 0;
    std::vector<std::string> angle;
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream in(ligne);
        std::string nom;
        if (!(in >> nom)) {
            continue;
        }
        std::set<std::string> fautes;
        std::string f;
        while (in >> f) {
            if (f != "AUCUN") {
                fautes.insert(f);
            }
        }
        const std::vector<int> rates = Tester(fautes);
        if (rates.empty()) {
            std::cout << nom << " PASSE\n";
        } else {
            std::cout << nom << " ECHOUE";
            for (int r : rates) {
                std::cout << " " << r;
            }
            std::cout << "\n";
        }
        if (fautes.empty()) {
            continue;
        }
        if (rates.empty()) {
            ++nonDetectes;
            angle.push_back(nom);
        } else {
            ++detectes;
        }
    }
    std::cout << "DETECTES " << detectes << "\n";
    std::cout << "NON_DETECTES " << nonDetectes << "\n";
    std::cout << "ANGLE_MORT";
    if (angle.empty()) {
        std::cout << " AUCUN";
    }
    for (const auto& a : angle) {
        std::cout << " " << a;
    }
    std::cout << "\n";
    return 0;
}