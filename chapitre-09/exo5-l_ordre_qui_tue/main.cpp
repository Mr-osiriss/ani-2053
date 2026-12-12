#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Etat {
    std::vector<std::pair<std::string, std::string>> deps;
    std::set<std::string> liberes;
};

static bool Liberer(Etat& e, const std::string& a, const std::string& verbe)
{
    if (e.liberes.count(a) > 0) {
        return true;
    }
    for (std::size_t i = 0; i < e.deps.size(); ++i) {
        if (e.deps[i].first == a && e.liberes.count(e.deps[i].second) > 0) {
            std::cout << "PLANTAGE " << a << " " << e.deps[i].second << "\n";
            return false;
        }
    }
    e.liberes.insert(a);
    std::cout << verbe << " " << a << "\n";
    return true;
}

static bool FermerBloc(Etat& e, std::vector<std::string>& bloc)
{
    for (std::size_t i = bloc.size(); i > 0; --i) {
        if (!Liberer(e, bloc[i - 1], "DETRUIT")) {
            return false;
        }
    }
    bloc.clear();
    return true;
}

int main()
{
    Etat e;
    std::vector<std::vector<std::string>> blocs(1);
    std::string ligne;
    while (std::getline(std::cin, ligne)) {
        std::istringstream in(ligne);
        std::string op;
        if (!(in >> op)) {
            continue;
        }
        if (op == "DECL") {
            std::string x;
            in >> x;
            blocs.back().push_back(x);
        } else if (op == "DEPEND") {
            std::string a;
            std::string b;
            in >> a >> b;
            e.deps.push_back(std::make_pair(a, b));
        } else if (op == "FERME") {
            std::string x;
            in >> x;
            if (!Liberer(e, x, "FERME")) {
                return 0;
            }
        } else if (op == "{") {
            blocs.push_back(std::vector<std::string>());
        } else if (op == "}") {
            if (!FermerBloc(e, blocs.back())) {
                return 0;
            }
            if (blocs.size() > 1) {
                blocs.pop_back();
            }
        }
    }
    while (!blocs.empty()) {
        if (!FermerBloc(e, blocs.back())) {
            return 0;
        }
        blocs.pop_back();
    }
    std::cout << "PROPRE\n";
    return 0;
}