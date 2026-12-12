#include <cstdio>
#include <iostream>
#include <string>

struct Camera {
    double cx = 0.0;
    double cy = 0.0;
    double zoom = 1.0;
};

static std::string Ecrire(double v, int chiffres)
{
    char tampon[64];
    std::snprintf(tampon, sizeof(tampon), "%.*f", chiffres, v);
    std::string s = tampon;
    if (!s.empty() && s[0] == '-' && s.find_first_not_of("-0.") == std::string::npos) {
        s = s.substr(1);
    }
    return s;
}

static void VersMonde(const Camera& c, double w, double h, double px, double py,
                      double& x, double& y)
{
    x = c.cx + (px - w / 2) / c.zoom;
    y = c.cy + (py - h / 2) / c.zoom;
}

int main()
{
    double w = 0.0;
    double h = 0.0;
    std::cin >> w >> h;
    Camera cam;
    std::string commande;
    while (std::cin >> commande) {
        if (commande == "VERS_MONDE") {
            double px = 0.0;
            double py = 0.0;
            std::cin >> px >> py;
            double x = 0.0;
            double y = 0.0;
            VersMonde(cam, w, h, px, py, x, y);
            std::cout << "MONDE " << Ecrire(x, 2) << " " << Ecrire(y, 2) << "\n";
        } else if (commande == "VERS_PIXEL") {
            double mx = 0.0;
            double my = 0.0;
            std::cin >> mx >> my;
            const double x = (mx - cam.cx) * cam.zoom + w / 2;
            const double y = (my - cam.cy) * cam.zoom + h / 2;
            std::cout << "PIXEL " << Ecrire(x, 2) << " " << Ecrire(y, 2) << "\n";
        } else if (commande == "DEPLACE") {
            double dx = 0.0;
            double dy = 0.0;
            std::cin >> dx >> dy;
            cam.cx = cam.cx - dx / cam.zoom;
            cam.cy = cam.cy - dy / cam.zoom;
        } else if (commande == "ZOOM") {
            double f = 1.0;
            double px = 0.0;
            double py = 0.0;
            std::cin >> f >> px >> py;
            double ax = 0.0;
            double ay = 0.0;
            VersMonde(cam, w, h, px, py, ax, ay);
            cam.zoom = cam.zoom * f;
            if (cam.zoom < 0.02) {
                cam.zoom = 0.02;
            }
            if (cam.zoom > 64.0) {
                cam.zoom = 64.0;
            }
            cam.cx = ax - (px - w / 2) / cam.zoom;
            cam.cy = ay - (py - h / 2) / cam.zoom;
        } else if (commande == "GRILLE") {
            double m = 1.0;
            std::cin >> m;
            double s = 1.0;
            while (s * cam.zoom < m) {
                s *= 2.0;
            }
            while (s * 0.5 * cam.zoom >= m) {
                s /= 2.0;
            }
            std::cout << "GRILLE " << Ecrire(s, 6) << "\n";
        } else if (commande == "ORIGINE") {
            cam = Camera();
        }
    }
    std::cout << "CENTRE " << Ecrire(cam.cx, 2) << " " << Ecrire(cam.cy, 2) << "\n";
    std::cout << "ZOOM " << Ecrire(cam.zoom, 2) << "\n";
    return 0;
}