#include "Dames/NkDamesRegles.h"
#include <iostream>
#include <string>
using namespace nkentseu;
using namespace nkentseu::jeux;
struct Resultat { int coups, blancs, noirs; NkDamesCamp gagnant; bool ok; std::string positions; };
Resultat jouer() {
    NkDamesPartie partie;
    NkDamesCamp gagnant = NkDamesCamp::NK_BLANC;
    int n = 0; bool ok = true; std::string positions;
    while (!partie.EstTerminee(gagnant) && n < 1000) {
        NkVector<NkDamesCoup> coups; partie.CoupsLegaux(coups);
        if (coups.Size() == 0 || !partie.Jouer(coups[0])) { ok = false; break; }
        ++n;
        for (int r = 0; r < 10; ++r) for (int c = 0; c < 10; ++c)
            positions.push_back(static_cast<char>(partie.Case(r, c)));
        positions.push_back(static_cast<char>(partie.Trait()));
    }
    bool finie = partie.EstTerminee(gagnant);
    NkVector<NkDamesCoup> coups; partie.CoupsLegaux(coups);
    ok = ok && finie && coups.Size() == 0 && gagnant != partie.Trait();
    return {n, partie.CompterPieces(NkDamesCamp::NK_BLANC), partie.CompterPieces(NkDamesCamp::NK_NOIR), gagnant, ok, positions};
}
int main() {
    Resultat a = jouer(), b = jouer();
    bool identique = a.ok && b.ok && a.coups == b.coups && a.blancs == b.blancs && a.noirs == b.noirs && a.gagnant == b.gagnant && a.positions == b.positions;
    std::cout << "partie : " << a.coups << " coups, blancs " << a.blancs << " pieces, noirs " << a.noirs << " pieces, gagnant " << (a.gagnant == NkDamesCamp::NK_BLANC ? "BLANC" : "NOIR") << (a.ok ? " OK\n" : " ECHEC\n");
    std::cout << (identique ? "rejouee : identique OK\n" : "rejouee : differente ECHEC\n");
    if (a.ok && identique) std::cout << "TOUS LES TESTS PASSENT\n";
    return a.ok && identique ? 0 : 1;
}
