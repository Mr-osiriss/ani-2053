#include <iostream>
#include <string>

int main()
{
    std::string mot;
    std::string mode;
    std::cin >> mot >> mode;
    const bool corrige = (mode == "AVEC_CORRECTION");
    long long n = 0;
    if (!(std::cin >> n)) {
        n = 0;
    }
    long long echecs = 0;
    long long aveugles = 0;
    for (long long i = 0; i < n; ++i) {
        std::string nom;
        long long x = 0;
        long long y = 0;
        long long w = 0;
        long long h = 0;
        int fx = 0;
        int fy = 0;
        if (!(std::cin >> nom >> x >> y >> w >> h >> fx >> fy)) {
            break;
        }
        long long au0 = x;
        long long av0 = y;
        long long au1 = x + w;
        long long av1 = y + h;
        if (fx == 1) {
            au0 = x + w;
            au1 = x;
        }
        if (fy == 1) {
            av0 = y + h;
            av1 = y;
        }
        long long u0 = x;
        long long v0 = y;
        long long u1 = x + w;
        long long v1 = y + h;
        if (corrige) {
            u0 = au0;
            v0 = av0;
            u1 = au1;
            v1 = av1;
        }
        std::string verdict;
        if (fx == 0 && fy == 0) {
            verdict = "AVEUGLE";
            ++aveugles;
        } else if (u0 == au0 && v0 == av0 && u1 == au1 && v1 == av1) {
            verdict = "OK";
        } else {
            verdict = "ECHEC";
            ++echecs;
        }
        std::cout << nom << " " << u0 << " " << v0 << " " << u1 << " " << v1;
        std::cout << " " << verdict << "\n";
    }
    std::cout << "ECHECS " << echecs << "\n";
    std::cout << "AVEUGLES " << aveugles << "\n";
    std::cout << "DEFAUT_PROUVE " << (echecs > 0 ? "OUI" : "NON") << "\n";
    return 0;
}