// Charge le même triangle annoncé en Z montant puis en Y montant, et affiche les sommets
// rendus par le chargeur COLLADA du moteur. À lancer dans le dossier de zup.dae et yup.dae.
#include "NKRenderer/Mesh/NkDAELoader.h"

#include <cstdio>

using namespace nkentseu;

static bool Montrer(const char *nom) {
    renderer::NkGLTFMeshData maillage;
    const bool charge = renderer::LoadDAE(NkString(nom), maillage);
    if (!charge) {
        std::printf("%s : REFUSE\n", nom);
        std::fflush(stdout);
        return false;
    }
    const unsigned nombre = static_cast<unsigned>(maillage.vertices.Size());
    std::printf("%s : %u sommets\n", nom, nombre);
    for (unsigned i = 0; i < nombre; ++i) {
        const auto &p = maillage.vertices[i].pos;
        std::printf("(%g, %g, %g)\n", p.x, p.y, p.z);
    }
    std::fflush(stdout);
    return true;
}

int main() {
    const bool zup = Montrer("zup.dae");
    const bool yup = Montrer("yup.dae");
    if (!zup || !yup) {
        return 1;
    }
    return 0;
}
