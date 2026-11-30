#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

namespace {

// "minutes:secondes", secondes sur deux chiffres, minutes sans plafond.
void EcrireDuree(long secondes) {
        const long minutes = secondes / 60;
        const long reste = secondes % 60;
        if (reste < 10)
                std::printf("%ld:0%ld", minutes, reste);
        else
                std::printf("%ld:%ld", minutes, reste);
}

struct NkDemarrage {
        std::string nom;
        long document = -1;
        long secours = -1;
        bool verrou = false;
};

} // namespace

int main() {
        std::vector<NkDemarrage> demarrages;

        char mot[256];
        while (std::scanf("%255s", mot) == 1) {
                NkDemarrage d;
                d.nom = mot;
                while (std::scanf("%255s", mot) == 1) {
                        if (std::strcmp(mot, "DOC") == 0 || std::strcmp(mot, "SECOURS") == 0) {
                                const bool document = std::strcmp(mot, "DOC") == 0;
                                char valeur[64];
                                if (std::scanf("%63s", valeur) != 1)
                                        break;
                                const long instant = std::strcmp(valeur, "-") == 0 ? -1 : std::strtol(valeur, nullptr, 10);
                                if (document)
                                        d.document = instant;
                                else
                                        d.secours = instant;
                        } else if (std::strcmp(mot, "VERROU") == 0) {
                                char valeur[64];
                                if (std::scanf("%63s", valeur) != 1)
                                        break;
                                d.verrou = std::strcmp(valeur, "PRIS") == 0;
                                break;
                        } else {
                                break;
                        }
                }
                demarrages.push_back(d);
        }

        long proposes = 0, effaces = 0, lectureSeule = 0;

        for (size_t i = 0; i < demarrages.size(); ++i) {
                const NkDemarrage &d = demarrages[i];
                std::printf("%s ", d.nom.c_str());

                if (d.verrou) {
                        std::printf("LECTURE_SEULE\n");
                        ++lectureSeule;
                } else if (d.secours < 0) {
                        std::printf(d.document < 0 ? "PLANCHE_VIDE\n" : "OUVRIR_DOCUMENT\n");
                } else if (d.document < 0) {
                        std::printf("PROPOSER SANS_NOM\n");
                        ++proposes;
                } else if (d.secours <= d.document) {
                        std::printf("EFFACER_SECOURS\n");
                        ++effaces;
                } else {
                        std::printf("PROPOSER ");
                        EcrireDuree(d.secours - d.document);
                        std::printf("\n");
                        ++proposes;
                }
        }

        std::printf("PROPOSES %ld\n", proposes);
        std::printf("EFFACES %ld\n", effaces);
        std::printf("LECTURE_SEULE %ld\n", lectureSeule);
        return 0;
}
