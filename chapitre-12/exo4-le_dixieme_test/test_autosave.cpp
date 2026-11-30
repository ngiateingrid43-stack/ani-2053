// Construction : g++ -std=c++17 -Wall -IApplications/NkRef/src -I<racines des modules>
//     test_autosave.cpp <objets du moteur> -o test_autosave
// Racines : Core/<Module>/src (arborescence actuelle) ou
//     Kernel/Foundation/<Module>/src (ancienne).

#include "NkRefAutosave.h"

#include <cstdio>

namespace {

using nkentseu::NkString;
using nkref::NkRefAutosave;

int g_justes = 0;
int g_echecs = 0;

void Verifier(int numero, const char *ceQuOnVerifie, bool juste) {
        std::printf("%d. %s %s\n", numero, ceQuOnVerifie, juste ? "OK" : "ECHEC");
        if (juste)
                ++g_justes;
        else
                ++g_echecs;
}

bool JamaisVraiSurUneHeure(NkRefAutosave &composant, int trames) {
        for (int i = 0; i < trames; ++i)
                if (composant.Tick(1.0f))
                        return false;
        return true;
}

} // namespace

int main() {
        {
                NkRefAutosave a(60.0f);
                Verifier(1, "sans modification, aucune sauvegarde en une heure", JamaisVraiSurUneHeure(a, 3600));
        }

        {
                NkRefAutosave a(60.0f);
                a.Touch();
                bool vrai = false;
                for (int i = 0; i < 59; ++i)
                        if (a.Tick(1.0f))
                                vrai = true;
                Verifier(2, "une modification n'est pas sauvee avant l'intervalle", !vrai);
        }

        {
                NkRefAutosave a(60.0f);
                a.Touch();
                bool vrai = false;
                for (int i = 0; i < 59; ++i)
                        a.Tick(1.0f);
                vrai = a.Tick(1.0f);
                Verifier(3, "la modification est sauvee a l'intervalle", vrai);
        }

        {
                NkRefAutosave a(60.0f);
                a.Touch();
                for (int i = 0; i < 60; ++i)
                        a.Tick(1.0f);
                a.Saved();
                Verifier(4, "apres une sauvegarde, plus rien sans modification", JamaisVraiSurUneHeure(a, 120));
        }

        {
                NkRefAutosave a(60.0f);
                JamaisVraiSurUneHeure(a, 3600);
                a.Touch();
                Verifier(5, "apres une longue attente, la modification est sauvee au Tick suivant", a.Tick(1.0f));
        }

        {
                NkRefAutosave a(10.0f);
                a.Touch();
                a.Saved();
                Verifier(6, "Saved() annule une sauvegarde en attente", JamaisVraiSurUneHeure(a, 100));
        }

        {
                const NkString document("D:/planches/personnages.nkref");
                const NkString secours = NkRefAutosave::BackupPath(document);
                Verifier(7, "le secours n'est pas le document", !(secours == document));
        }

        {
                const NkString document("D:/planches/personnages.nkref");
                const NkString secours = NkRefAutosave::BackupPath(document);
                bool commence = secours.Size() >= document.Size();
                for (nkentseu::usize i = 0; commence && i < document.Size(); ++i)
                        if (secours[i] != document[i])
                                commence = false;
                Verifier(8, "le secours commence par le chemin du document", commence);
        }

        {
                const NkString secours = NkRefAutosave::BackupPath(NkString());
                Verifier(9, "une planche sans nom a quand meme un secours", secours.Size() > 0u);
        }

        {
                NkRefAutosave a(60.0f);
                a.Touch();
                a.Tick(-30.0f);
                a.Tick(-30.0f);
                a.Tick(0.0f);
                const bool pasAvance = !a.Tick(59.0f);
                const bool arrive = a.Tick(1.0f);
                Verifier(10, "un temps nul ou negatif ne fait pas avancer le compteur", pasAvance && arrive);
        }

        if (g_echecs == 0)
                std::printf("TOUS LES TESTS PASSENT\n");
        else
                std::printf("%d TEST(S) EN ECHEC\n", g_echecs);
        return g_echecs == 0 ? 0 : 1;
}
