#include <cmath>
#include <iostream>
#include <string>
#include <vector>

struct Vignette {
    std::string nom;
    double x = 0.0;
    double y = 0.0;
    double demiL = 0.0;
    double demiH = 0.0;
};

static bool Touche(const Vignette& im, double px, double py)
{
    return std::fabs(px - im.x) <= im.demiL && std::fabs(py - im.y) <= im.demiH;
}

int main()
{
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    std::vector<Vignette> images;
    for (long long i = 0; i < n; ++i) {
        Vignette im;
        double largeur = 0.0;
        double hauteur = 0.0;
        double echelle = 1.0;
        std::cin >> im.nom >> im.x >> im.y >> largeur >> hauteur >> echelle;
        im.demiL = largeur * echelle / 2.0;
        im.demiH = hauteur * echelle / 2.0;
        images.push_back(im);
    }
    long long q = 0;
    if (!(std::cin >> q)) {
        q = 0;
    }
    long long erreurs = 0;
    for (long long k = 1; k <= q; ++k) {
        double px = 0.0;
        double py = 0.0;
        std::cin >> px >> py;
        std::string a = "AUCUN";
        std::string b = "AUCUN";
        for (std::size_t i = images.size(); i > 0; --i) {
            if (Touche(images[i - 1], px, py)) {
                a = images[i - 1].nom;
                break;
            }
        }
        for (std::size_t i = 0; i < images.size(); ++i) {
            if (Touche(images[i], px, py)) {
                b = images[i].nom;
                break;
            }
        }
        if (a != b) {
            ++erreurs;
        }
        std::cout << "CLIC " << k << " " << a << " " << b << "\n";
    }
    std::cout << "ERREURS " << erreurs << "\n";
    return 0;
}