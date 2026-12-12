// Chapitre 09, exercice 2 : les promesses d'une signature.
// Une vue const n'accepte que les méthodes marquées const.
#include "NkRef/NkRefView.h"

#include <cstdio>

int main()
{
    const nkref::NkRefView vue{};

    const nkref::NkVec2f pixel{900.0f, 600.0f};
    const nkref::NkVec2f viewport{1600.0f, 900.0f};

    const nkref::NkVec2f monde = vue.PixelToWorld(pixel, viewport);
    const nkref::float32 pas = vue.GridSpacing(24.0f);

    std::printf("PixelToWorld(900, 600) = (%.2f, %.2f)\n", (double)monde.x, (double)monde.y);
    std::printf("GridSpacing(24) = %.2f\n", (double)pas);

    // Ligne refusée par le compilateur : PanByPixels n'est pas const.
    // vue.PanByPixels(1.0f, 0.0f);

    return 0;
}

// Verification des promesses dans les corps (moteur Nkentseu, commit 554d360) :
// - PixelToWorld (NkRefView.h:33) : const NkVec2f &pixel, const NkVec2f &viewport, const final.
//   Corps (l.34-35) : pixel et viewport sont seulement lus ; center et zoom sont lus, jamais
//   assignes. Tenues.
// - GridSpacing (NkRefView.h:76) : const final. minPixels est passe par valeur : 0 promesse.
//   Corps (l.77-82) : seule la locale s est modifiee ; zoom est lu dans les deux while. Tenue.
// - Contains (NkRefBoard.h:90) : static, const NkRefItem &it, const NkVec2f &worldPoint.
//   Pas de const final : static, pas de this. Corps (l.91-93) : it et worldPoint ne sont que
//   transmis a WorldToLocal et HalfSize, qui les prennent eux aussi par const& ; aucun membre
//   de NkRefBoard n'est touche. Tenues.
// - HitTest (NkRefBoard.h:111) : const NkVec2f &worldPoint, const final.
//   Corps (l.112-116) : items est seulement parcouru (items[i] en lecture), worldPoint est
//   transmis a Contains (const&). Tenues.
// - HasSelection (NkRefBoard.h:164) : const final.
//   Corps (l.165-168) : items[i].selected est lu, jamais ecrit ; active n'est pas touche. Tenue.
// Aucune des cinq n'est noexcept.
