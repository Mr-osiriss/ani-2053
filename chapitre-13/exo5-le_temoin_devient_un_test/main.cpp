#include <iostream>
#include <string>
#include <vector>

int main()
{
    std::string mot;
    long long w = 0;
    long long h = 0;
    std::cin >> mot >> w >> h;
    std::vector<long long> tex(static_cast<std::size_t>(w * h), 0);
    for (auto& t : tex) {
        std::cin >> t;
    }
    long long k = 0;
    if (!(std::cin >> k)) {
        k = 0;
    }
    long long aveugles = 0;
    long long echecs = 0;
    for (long long t = 0; t < k; ++t) {
        std::string nom;
        std::string flip;
        if (!(std::cin >> nom >> flip)) {
            break;
        }
        const bool fx = flip.find('X') != std::string::npos;
        const bool fy = flip.find('Y') != std::string::npos;
        std::vector<long long> attendu(tex.size(), 0);
        bool trouve = false;
        long long px = 0;
        long long py = 0;
        for (long long y = 0; y < h; ++y) {
            for (long long x = 0; x < w; ++x) {
                const long long sx = fx ? w - 1 - x : x;
                const long long sy = fy ? h - 1 - y : y;
                const long long a = tex[static_cast<std::size_t>(sy * w + sx)];
                attendu[static_cast<std::size_t>(y * w + x)] = a;
                if (!trouve && a != tex[static_cast<std::size_t>(y * w + x)]) {
                    trouve = true;
                    px = x;
                    py = y;
                }
            }
        }
        long long diff = 0;
        for (std::size_t i = 0; i < attendu.size(); ++i) {
            long long v = 0;
            std::cin >> v;
            if (v != attendu[i]) {
                ++diff;
            }
        }
        if (!trouve) {
            ++aveugles;
            std::cout << nom << " AVEUGLE\n";
            continue;
        }
        std::cout << nom << " PIXEL " << px << " " << py << " ATTENDU ";
        std::cout << attendu[static_cast<std::size_t>(py * w + px)];
        if (diff == 0) {
            std::cout << " OK\n";
        } else {
            ++echecs;
            std::cout << " ECHEC " << diff << "\n";
        }
    }
    std::cout << "AVEUGLES " << aveugles << "\n";
    std::cout << "ECHECS " << echecs << "\n";
    return 0;
}