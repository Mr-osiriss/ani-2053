#include <cstdint>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Lecteur {
    std::vector<unsigned char> octets;
    std::size_t pos = 0;
    bool ok = true;

    bool Reste(std::size_t n)
    {
        if (!ok || octets.size() - pos < n) {
            ok = false;
        }
        return ok;
    }

    std::uint32_t U8()
    {
        if (!Reste(1)) {
            return 0;
        }
        return octets[pos++];
    }

    std::uint32_t U32()
    {
        if (!Reste(4)) {
            return 0;
        }
        std::uint32_t v = 0;
        for (int i = 3; i >= 0; --i) {
            v = (v << 8) | octets[pos + static_cast<std::size_t>(i)];
        }
        pos += 4;
        return v;
    }

    float F32()
    {
        const std::uint32_t v = U32();
        float f = 0.0f;
        std::memcpy(&f, &v, sizeof(f));
        return f;
    }

    void Saute(std::uint32_t n)
    {
        if (Reste(n)) {
            pos += n;
        }
    }
};

static std::string Ecrire(float v)
{
    char tampon[64];
    std::snprintf(tampon, sizeof(tampon), "%.2f", static_cast<double>(v));
    std::string s = tampon;
    if (!s.empty() && s[0] == '-' && s.find_first_not_of("-0.") == std::string::npos) {
        s = s.substr(1);
    }
    return s;
}

int main()
{
    long long t = 0;
    if (!(std::cin >> t)) {
        t = 0;
    }
    Lecteur in;
    std::string hex;
    for (long long i = 0; i < t && std::cin >> hex; ++i) {
        in.octets.push_back(static_cast<unsigned char>(std::stoul(hex, nullptr, 16)));
    }
    if (!in.Reste(4)) {
        std::cout << "TRONQUE\n";
        return 0;
    }
    const unsigned char magique[4] = {0x4E, 0x4B, 0x52, 0x46};
    if (std::memcmp(in.octets.data(), magique, 4) != 0) {
        std::cout << "PAS_UNE_PLANCHE\n";
        return 0;
    }
    in.pos = 4;
    const std::uint32_t version = in.U32();
    if (!in.ok) {
        std::cout << "TRONQUE\n";
        return 0;
    }
    if (version != 1) {
        std::cout << "VERSION_INCONNUE " << version << "\n";
        return 0;
    }
    std::ostringstream out;
    const float cx = in.F32();
    const float cy = in.F32();
    const float zoom = in.F32();
    out << "VUE " << Ecrire(cx) << " " << Ecrire(cy) << " " << Ecrire(zoom) << "\n";
    const std::uint32_t theme = in.U8();
    const std::uint32_t grille = in.U8();
    in.Saute(2);
    out << "THEME " << (theme != 0 ? "SOMBRE" : "CLAIR") << "\n";
    out << "GRILLE " << (grille == 0 ? "AFFICHEE" : "CACHEE") << "\n";
    const std::uint32_t n = in.U32();
    out << "IMAGES " << n << "\n";
    for (std::uint32_t k = 1; k <= n && in.ok; ++k) {
        const float x = in.F32();
        const float y = in.F32();
        const float echelle = in.F32();
        const float rotation = in.F32();
        const float opacite = in.F32();
        const std::uint32_t mx = in.U8();
        const std::uint32_t my = in.U8();
        in.Saute(2);
        const std::uint32_t largeur = in.U32();
        const std::uint32_t hauteur = in.U32();
        const std::uint32_t taille = in.U32();
        in.Saute(taille);
        out << "IMAGE " << k << " " << Ecrire(x) << " " << Ecrire(y) << " ";
        out << Ecrire(echelle) << " " << Ecrire(rotation) << " " << Ecrire(opacite) << " ";
        out << (mx != 0 ? 1 : 0) << " " << (my != 0 ? 1 : 0) << " ";
        out << largeur << " " << hauteur << " " << taille << "\n";
    }
    const std::uint32_t m = in.U32();
    out << "TRAITS " << m << "\n";
    for (std::uint32_t k = 1; k <= m && in.ok; ++k) {
        const std::uint32_t r = in.U8();
        const std::uint32_t g = in.U8();
        const std::uint32_t b = in.U8();
        const std::uint32_t a = in.U8();
        const float epaisseur = in.F32();
        const std::uint32_t p = in.U32();
        out << "TRAIT " << k << " " << r << " " << g << " " << b << " " << a << " ";
        out << Ecrire(epaisseur) << " " << p << "\n";
        for (std::uint32_t j = 0; j < p && in.ok; ++j) {
            const float px = in.F32();
            const float py = in.F32();
            out << "POINT " << Ecrire(px) << " " << Ecrire(py) << "\n";
        }
    }
    if (!in.ok) {
        std::cout << "TRONQUE\n";
        return 0;
    }
    std::cout << out.str();
    return 0;
}