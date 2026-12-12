#include <iostream>
#include <string>

int main()
{
    std::string mot;
    long long w = 0;
    long long h = 0;
    long long cx = 0;
    long long cy = 0;
    long long z = 1;
    std::string motZoom;
    std::cin >> mot >> w >> h;
    std::cin >> mot >> cx >> cy >> motZoom >> z;
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    long long repares = 0;
    long long casses = 0;
    long long intacts = 0;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        std::string genre;
        long long x = 0;
        long long y = 0;
        if (!(std::cin >> nom >> genre >> x >> y)) {
            break;
        }
        const long long px = (x - cx) * z + w / 2;
        const long long py = (y - cy) * z + h / 2;
        long long donneX = x;
        long long donneY = y;
        long long vouluX = px;
        long long vouluY = py;
        if (genre == "MAIN") {
            donneX = px;
            donneY = py;
        } else if (genre == "ECRAN") {
            vouluX = x;
            vouluY = y;
        }
        const long long ax = donneX;
        const long long ay = donneY;
        const long long bx = (donneX - cx) * z + w / 2;
        const long long by = (donneY - cy) * z + h / 2;
        const bool justeAvant = (ax == vouluX && ay == vouluY);
        const bool justeApres = (bx == vouluX && by == vouluY);
        std::string statut;
        if (justeApres && justeAvant) {
            statut = "INTACT";
            ++intacts;
        } else if (justeApres) {
            statut = "REPARE";
            ++repares;
        } else {
            statut = "CASSE";
            ++casses;
        }
        std::cout << nom << " AVANT " << ax << " " << ay;
        std::cout << " APRES " << bx << " " << by << " " << statut << "\n";
    }
    std::cout << "REPARES " << repares << "\n";
    std::cout << "CASSES " << casses << "\n";
    std::cout << "INTACTS " << intacts << "\n";
    return 0;
}