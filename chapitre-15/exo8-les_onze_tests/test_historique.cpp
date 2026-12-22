#include "NkRefHistorique.h"
#include <iostream>
using namespace nkref;
static bool egaux(const NkRefBoard &a, const NkRefBoard &b) {
    if (a.active != b.active || a.items.Size() != b.items.Size()) return false;
    for (usize i = 0; i < a.items.Size(); ++i) {
        const NkRefItem &x = a.items[i], &y = b.items[i];
        if (x.id != y.id || x.pos.x != y.pos.x || x.pos.y != y.pos.y || x.scale != y.scale ||
            x.rotationDeg != y.rotationDeg || x.opacity != y.opacity || x.mirrorX != y.mirrorX ||
            x.mirrorY != y.mirrorY || x.texW != y.texW || x.texH != y.texH ||
            x.selected != y.selected || x.sourcePath != y.sourcePath) return false;
    }
    return true;
}
int main() {
    bool ok[11] = {};
    NkRefBoard p; NkRefHistorique h;
    ok[0] = !h.PeutAnnuler() && !h.PeutRefaire() && !h.Annuler(p);
    p.AddItem({4, 9}, 40, 80, "image.png"); p.Select(0, false);
    NkRefBoard avant = p; h.Avant(p, 0); NkVector<int32> suppr; p.RemoveSelected(suppr);
    ok[1] = p.items.Empty() && p.active == -1 && suppr.Size() == 1 && h.PeutAnnuler();
    ok[2] = h.Annuler(p) && egaux(p, avant) && h.PeutRefaire();
    ok[3] = h.Refaire(p) && p.items.Empty() && p.active == -1;
    ok[4] = h.Annuler(p) && h.PeutRefaire() && egaux(p, avant);
    h.Avant(p, 0); p.MoveSelected({2, 0});
    ok[5] = !h.PeutRefaire() && !h.Refaire(p) && p.items[0].pos.x == 6;
    h.Vider(); float32 depart = p.items[0].pos.x;
    for (int i = 0; i < 100; ++i) { h.Avant(p, 7); p.MoveSelected({1, 0}); }
    h.FinDuGeste(); ok[6] = h.Annuler(p) && !h.PeutAnnuler();
    ok[7] = p.items[0].pos.x == depart && p.items[0].pos.y == 9;
    h.Vider(); h.Avant(p, 8); p.MoveSelected({3, 0}); h.FinDuGeste();
    h.Avant(p, 8); p.MoveSelected({4, 0}); h.FinDuGeste();
    ok[8] = h.Annuler(p) && p.items[0].pos.x == depart+3 && h.Annuler(p) && p.items[0].pos.x == depart && !h.PeutAnnuler();
    NkRefHistorique borne(2); for (int i = 0; i < 3; ++i) { borne.Avant(p, 0); p.MoveSelected({1, 0}); }
    ok[9] = borne.Annuler(p) && borne.Annuler(p) && !borne.Annuler(p) && p.items[0].pos.x == depart+1;
    h.Vider(); h.Avant(p, 0); p.items[0].rotationDeg = 17; p.items[0].mirrorX = true;
    p.items[0].opacity = 0.4f; p.items[0].sourcePath = "nouvelle.png";
    NkRefBoard attendu = p; ok[10] = h.Annuler(p) && h.Refaire(p) && egaux(p, attendu);
    bool tout = true; for (int i = 0; i < 11; ++i) { std::cout << i+1 << ' ' << (ok[i] ? "OK" : "ECHEC") << '\n'; tout = tout && ok[i]; }
    if (tout) std::cout << "TOUS LES TESTS PASSENT\n";
    return tout ? 0 : 1;
}
