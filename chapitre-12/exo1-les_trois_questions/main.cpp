#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

bool Egal(const std::string &gauche, const std::string &droite) {
        return gauche == droite;
}

bool Dans(const std::vector<std::string> &liste, const std::string &mot) {
        for (size_t i = 0; i < liste.size(); ++i)
                if (liste[i] == mot)
                        return true;
        return false;
}

struct NkComposant {
        std::string nom;
        std::vector<std::string> besoins;
        std::vector<std::string> modifiees;
        long tests = 0;
};

} // namespace

int main() {
        std::vector<std::string> intouchables;
        std::vector<NkComposant> composants;

        char mot[16384];
        if (std::scanf("%16383s", mot) == 1) {
                if (Egal(mot, "INTOUCHABLES")) {
                        long k = 0;
                        if (std::scanf("%ld", &k) != 1)
                                k = 0;
                        if (k < 0)
                                k = 0;
                        for (long i = 0; i < k; ++i) {
                                char partie[256];
                                if (std::scanf("%255s", partie) != 1)
                                        break;
                                intouchables.push_back(partie);
                        }
                } else {
                        long k = std::strtol(mot, nullptr, 10);
                        for (long i = 0; i < k; ++i) {
                                char partie[256];
                                if (std::scanf("%255s", partie) != 1)
                                        break;
                                intouchables.push_back(partie);
                        }
                }
        }

        long n = 0;
        if (std::scanf("%ld", &n) != 1)
                n = 0;
        if (n < 0)
                n = 0;

        for (long i = 0; i < n; ++i) {
                NkComposant c;
                char nom[256];
                if (std::scanf("%255s", nom) != 1)
                        break;
                c.nom = nom;

                long b = 0;
                if (std::scanf("%ld", &b) != 1)
                        break;
                if (b < 0)
                        b = 0;
                for (long j = 0; j < b; ++j) {
                        char besoin[256];
                        if (std::scanf("%255s", besoin) != 1)
                                break;
                        c.besoins.push_back(besoin);
                }

                long t = 0;
                if (std::scanf("%ld", &t) != 1)
                        break;
                if (t < 0)
                        t = 0;
                for (long j = 0; j < t; ++j) {
                        char partie[256];
                        if (std::scanf("%255s", partie) != 1)
                                break;
                        c.modifiees.push_back(partie);
                }

                long e = 0;
                if (std::scanf("%ld", &e) != 1)
                        e = 0;
                c.tests = e < 0 ? 0 : e;

                composants.push_back(c);
        }

        const char *const glue[] = {"FENETRE", "SOURIS", "CLAVIER", "GPU"};
        const char *const separer[] = {"DISQUE", "HORLOGE", "RESEAU"};

        long purs = 0, aRevoir = 0, filets = 0;
        std::vector<const NkComposant *> prets;

        for (size_t i = 0; i < composants.size(); ++i) {
                const NkComposant &c = composants[i];

                const char *lieu = "FICHIER_PUR";
                for (size_t j = 0; j < sizeof(glue) / sizeof(glue[0]) && Egal(lieu, "FICHIER_PUR"); ++j)
                        if (Dans(c.besoins, glue[j]))
                                lieu = "GLUE";
                if (Egal(lieu, "FICHIER_PUR"))
                        for (size_t j = 0; j < sizeof(separer) / sizeof(separer[0]); ++j)
                                if (Dans(c.besoins, separer[j])) {
                                        lieu = "DECOUPER";
                                        break;
                                }

                std::string touche = "INTACT";
                for (size_t j = 0; j < c.modifiees.size(); ++j)
                        if (Dans(intouchables, c.modifiees[j])) {
                                touche = "REVOIR " + c.modifiees[j];
                                break;
                        }

                const bool filetExistant = c.tests > 0;
                const char *filet = filetExistant ? "FILET_EXISTANT" : "FILET_D_ABORD";

                std::printf("%s %s %s %s\n", c.nom.c_str(), lieu, touche.c_str(), filet);

                if (Egal(lieu, "FICHIER_PUR"))
                        ++purs;
                if (!Egal(touche, "INTACT"))
                        ++aRevoir;
                if (!filetExistant)
                        ++filets;
                if (Egal(touche, "INTACT") && filetExistant)
                        prets.push_back(&c);
        }

        std::printf("PURS %ld\n", purs);
        std::printf("A_REVOIR %ld\n", aRevoir);
        std::printf("FILETS_A_POSER %ld\n", filets);
        std::printf("PRETS");
        if (prets.empty())
                std::printf(" AUCUN");
        else
                for (size_t i = 0; i < prets.size(); ++i)
                        std::printf(" %s", prets[i]->nom.c_str());
        std::printf("\n");
        return 0;
}
