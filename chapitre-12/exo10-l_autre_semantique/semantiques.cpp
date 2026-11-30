// Construction : g++ -std=c++17 -Wall -IApplications/NkRef/src -I<racines des modules>
//     semantiques.cpp <objets du moteur> -o semantiques
// Racines : Core/<Module>/src (arborescence actuelle) ou
//     Kernel/Foundation/<Module>/src (ancienne).

#include "NkRefAutosave.h"
#include "NkRefAutosaveModif.h"

#include <cstdio>

namespace {

const nkentseu::float32 kIntervalle = 60.0f;
const int kAppelDuTouch = 150;
const int kDepartDeLArtiste = 170;
const int kAppels = 3600; // une heure, une seconde par appel

void Distingue() {
        nkref::NkRefAutosave depuisSauvegarde(kIntervalle);
        nkref::NkRefAutosaveModif depuisModification(kIntervalle);

        bool sauvegarde = false;
        bool modification = false;
        for (int i = 0; i < kAppels; ++i) {
                depuisSauvegarde.Tick(1.0f);
                depuisModification.Tick(1.0f);
        }
        depuisSauvegarde.Touch();
        depuisModification.Touch();
        sauvegarde = depuisSauvegarde.Tick(1.0f);
        modification = depuisModification.Tick(1.0f);

        std::printf("distingue : sauvegarde %s, modification %s\n", sauvegarde ? "OK" : "ECHEC",
                    modification ? "ECHEC" : "OK");
}

template <typename Composant>
void Scenario(const char *prefixe) {
        Composant composant(kIntervalle);
        int secours = 0;
        for (int appel = 1; appel <= kAppels; ++appel) {
                if (appel == kAppelDuTouch)
                        composant.Touch();
                if (composant.Tick(1.0f)) {
                        secours = appel;
                        composant.Saved();
                        break;
                }
        }
        const int fenetre = secours > 0 ? secours - kAppelDuTouch : 0;
        const bool avantLeDepart = secours > 0 && secours <= kDepartDeLArtiste;
        std::printf("%s : touche %d, secours %d, fenetre %d, avant le depart : %s\n", prefixe, kAppelDuTouch,
                    secours, fenetre, avantLeDepart ? "oui" : "non");
}

} // namespace

int main() {
        Distingue();
        Scenario<nkref::NkRefAutosave>("depuis la sauvegarde");
        Scenario<nkref::NkRefAutosaveModif>("depuis la modification");
        return 0;
}
