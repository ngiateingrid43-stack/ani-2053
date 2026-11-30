#include <cstdio>
#include <cstring>
#include <string>

namespace {

class NkAutosave {
      public:
        explicit NkAutosave(long intervalle) : m_intervalle(intervalle) {}

        void Touch() { m_change = true; }

        bool Tick(long secondes) {
                if (secondes > 0) {
                        m_ecoule += secondes;
                        m_instant += secondes;
                }
                return m_change && m_ecoule >= m_intervalle;
        }

        void Saved() {
                m_change = false;
                m_ecoule = 0;
        }

        long Instant() const { return m_instant; }
        bool EnAttente() const { return m_change; }

      private:
        long m_intervalle = 0;
        long m_ecoule = 0;
        long m_instant = 0;
        bool m_change = false;
};

std::string NomDuSecours(const std::string &document) {
        if (document == "-")
                return std::string("planche-sans-nom.nkref.auto");
        return document + ".auto";
}

} // namespace

int main() {
        char mot[256];
        long intervalle = 0;
        std::string document = "-";

        if (std::scanf("%255s", mot) == 1 && std::strcmp(mot, "INTERVALLE") == 0) {
                if (std::scanf("%ld", &intervalle) != 1)
                        intervalle = 0;
                if (std::scanf("%255s", mot) == 1 && std::strcmp(mot, "DOCUMENT") == 0) {
                        char chemin[4096];
                        if (std::scanf("%4095s", chemin) == 1)
                                document = chemin;
                }
        }

        NkAutosave composant(intervalle);
        bool disqueOk = true;
        long sauvegardes = 0, echecs = 0;

        char commande[256];
        while (std::scanf("%255s", commande) == 1) {
                if (std::strcmp(commande, "TOUCH") == 0) {
                        composant.Touch();
                } else if (std::strcmp(commande, "TICK") == 0) {
                        long d = 0;
                        if (std::scanf("%ld", &d) != 1)
                                continue;
                        if (!composant.Tick(d))
                                continue;
                        if (disqueOk) {
                                std::printf("%ld SECOURS\n", composant.Instant());
                                ++sauvegardes;
                                composant.Saved();
                        } else {
                                std::printf("%ld ECHEC\n", composant.Instant());
                                ++echecs;
                        }
                } else if (std::strcmp(commande, "CTRL_S") == 0) {
                        if (disqueOk) {
                                std::printf("%ld MANUELLE\n", composant.Instant());
                                composant.Saved();
                        } else {
                                std::printf("%ld MANUELLE_ECHEC\n", composant.Instant());
                                ++echecs;
                        }
                } else if (std::strcmp(commande, "DISQUE") == 0) {
                        char etat[64];
                        if (std::scanf("%63s", etat) == 1)
                                disqueOk = std::strcmp(etat, "OK") == 0;
                }
        }

        std::printf("SAUVEGARDES %ld\n", sauvegardes);
        std::printf("ECHECS %ld\n", echecs);
        std::printf("EN_ATTENTE %s\n", composant.EnAttente() ? "OUI" : "NON");
        std::printf("SECOURS_NOM %s\n", NomDuSecours(document).c_str());
        return 0;
}
