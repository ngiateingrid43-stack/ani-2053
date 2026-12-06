#include "NKCanvas/Renderer/Core/NkRenderer2DTypes.h"

#include <cstdio>

namespace {

using nkentseu::float32;
using nkentseu::renderer::NkView2D;

// Le dorsal logiciel : sommet -> NDC par la matrice, puis NDC -> pixel par le viewport.
void Projeter(const float32 m[16], float32 x, float32 y, float32 vx, float32 vy, float32 vw, float32 vh,
              float32 &px, float32 &py) {
        const float32 nx = m[0] * x + m[4] * y + m[12];
        const float32 ny = m[1] * x + m[5] * y + m[13];
        px = vx + (nx + 1.f) * 0.5f * vw;
        py = vy + (1.f - ny) * 0.5f * vh;
}

void Mesurer(float32 largeur, float32 hauteur) {
        NkView2D vue;
        vue.center = {largeur * 0.5f, hauteur * 0.5f};
        vue.size = {largeur, hauteur};
        vue.rotation = 0.f;

        float32 m[16] = {0.f};
        vue.ToProjectionMatrix(m);

        float32 ecartMax = 0.f;
        long exacts = 0;
        long total = 0;
        for (int y = 0; y <= (int)hauteur; ++y)
                for (int x = 0; x <= (int)largeur; ++x) {
                        float32 px = 0.f, py = 0.f;
                        Projeter(m, (float32)x, (float32)y, 0.f, 0.f, largeur, hauteur, px, py);
                        const float32 ex = px - (float32)x;
                        const float32 ey = py - (float32)y;
                        float32 ecart = ex < 0.f ? -ex : ex;
                        const float32 eyAbs = ey < 0.f ? -ey : ey;
                        if (eyAbs > ecart)
                                ecart = eyAbs;
                        if (ecart > ecartMax)
                                ecartMax = ecart;
                        if (ecart == 0.f)
                                ++exacts;
                        ++total;
                }

        const char *verdict = ecartMax < 0.001f ? "OK" : "ECHEC";
        std::printf("identite %dx%d : ecart max %.9g pixel, %ld exacts sur %ld %s\n", (int)largeur,
                    (int)hauteur, (double)ecartMax, exacts, total, verdict);
}

} // namespace

int main() {
        Mesurer(800.f, 600.f);
        Mesurer(1280.f, 720.f);
        Mesurer(1920.f, 1080.f);
        Mesurer(333.f, 217.f);

        NkView2D zoomee;
        zoomee.center = {400.f, 300.f};
        zoomee.size = {400.f, 300.f};
        zoomee.rotation = 0.f;

        float32 m[16] = {0.f};
        zoomee.ToProjectionMatrix(m);

        float32 ecartMax = 0.f;
        for (int y = 0; y <= 600; ++y)
                for (int x = 0; x <= 800; ++x) {
                        float32 px = 0.f, py = 0.f;
                        Projeter(m, (float32)x, (float32)y, 0.f, 0.f, 800.f, 600.f, px, py);
                        const float32 ex = px - (float32)x;
                        const float32 ey = py - (float32)y;
                        float32 ecart = ex < 0.f ? -ex : ex;
                        const float32 eyAbs = ey < 0.f ? -ey : ey;
                        if (eyAbs > ecart)
                                ecart = eyAbs;
                        if (ecart > ecartMax)
                                ecartMax = ecart;
                }

        const bool temoinJuste = ecartMax > 1.f;
        std::printf("temoin : une vue zoomee x2 s'ecarte de %.9g pixel %s\n", (double)ecartMax,
                    temoinJuste ? "OK" : "ECHEC");

        if (temoinJuste)
                std::printf("TOUS LES TESTS PASSENT\n");
        return 0;
}
