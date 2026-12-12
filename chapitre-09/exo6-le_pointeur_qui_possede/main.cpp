#include <iostream>
#include <map>
#include <string>
#include <vector>

struct Ligne {
    std::string op;
    std::string a;
    std::string b;
};

struct Programme {
    std::map<std::string, std::size_t> index;
    std::vector<std::string> noms;
    std::vector<long long> tient;
    long long detruits = 0;

    std::size_t Variable(const std::string& nom)
    {
        auto it = index.find(nom);
        if (it != index.end()) {
            return it->second;
        }
        index[nom] = noms.size();
        noms.push_back(nom);
        tient.push_back(0);
        return noms.size() - 1;
    }

    void Detruire(long long objet)
    {
        if (objet != 0) {
            std::cout << "DETRUIT " << objet << "\n";
            ++detruits;
        }
    }
};

int main()
{
    long long n = 0;
    std::cin >> n;
    std::vector<Ligne> lignes;
    bool copie = false;
    for (long long k = 1; k <= n; ++k) {
        Ligne l;
        std::cin >> l.op >> l.a;
        if (l.op == "MOVE" || l.op == "COPY") {
            std::cin >> l.b;
        }
        if (l.op == "COPY") {
            std::cout << "REFUSE " << k << "\n";
            copie = true;
        }
        lignes.push_back(l);
    }
    if (copie) {
        return 0;
    }
    Programme p;
    long long crees = 0;
    long long nuls = 0;
    for (std::size_t k = 0; k < lignes.size(); ++k) {
        const Ligne& l = lignes[k];
        const std::size_t a = p.Variable(l.a);
        if (l.op == "NEW") {
            ++crees;
            const long long ancien = p.tient[a];
            p.Detruire(ancien);
            p.tient[a] = crees;
        } else if (l.op == "MOVE") {
            const std::size_t b = p.Variable(l.b);
            const long long objet = p.tient[a];
            p.tient[a] = 0;
            p.Detruire(p.tient[b]);
            p.tient[b] = objet;
        } else if (l.op == "RESET") {
            p.Detruire(p.tient[a]);
            p.tient[a] = 0;
        } else if (l.op == "USE") {
            if (p.tient[a] == 0) {
                std::cout << "NUL " << (k + 1) << " " << l.a << "\n";
                ++nuls;
            }
        }
    }
    for (std::size_t i = p.noms.size(); i > 0; --i) {
        p.Detruire(p.tient[i - 1]);
        p.tient[i - 1] = 0;
    }
    std::cout << "CREES " << crees << "\n";
    std::cout << "DETRUITS " << p.detruits << "\n";
    std::cout << "NULS " << nuls << "\n";
    return 0;
}