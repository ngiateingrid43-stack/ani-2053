#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace {

struct NkEvenement {
        long seconde = 0;
        std::string quoi;
};

} // namespace

int main() {
        std::string mode = "NAIF";
        long intervalle = 1;
        std::string document = "-";
        std::vector<NkEvenement> evenements;

        char mot[256];
        while (std::scanf("%255s", mot) == 1) {
                if (std::strcmp(mot, "MODE") == 0) {
                        char valeur[64];
                        if (std::scanf("%63s", valeur) == 1)
                                mode = valeur;
                } else if (std::strcmp(mot, "INTERVALLE") == 0) {
                        if (std::scanf("%ld", &intervalle) != 1)
                                intervalle = 0;
                } else if (std::strcmp(mot, "DOCUMENT") == 0) {
                        char chemin[4096];
                        if (std::scanf("%4095s", chemin) == 1)
                                document = chemin;
                } else {
                        NkEvenement e;
                        e.seconde = std::strtol(mot, nullptr, 10);
                        char quoi[64];
                        if (std::scanf("%63s", quoi) == 1) {
                                e.quoi = quoi;
                                evenements.push_back(e);
                        }
                }
        }

        std::stable_sort(evenements.begin(), evenements.end(),
                         [](const NkEvenement &a, const NkEvenement &b) { return a.seconde < b.seconde; });

        const bool naif = mode == "NAIF";

        std::string cheminCourant = document;
        bool etoile = false;
        long changements = 0;
        long ecoule = 0;
        bool change = false;
        std::map<std::string, long> contenu;
        contenu[document] = 0;

        const long derniere = evenements.empty() ? 0 : evenements.back().seconde;
        long fin = 0;
        size_t suivant = 0;

        for (long s = 0; s <= derniere; ++s) {
                bool finIci = false;
                while (suivant < evenements.size() && evenements[suivant].seconde == s) {
                        const std::string quoi = evenements[suivant].quoi;
                        ++suivant;
                        if (quoi == "FIN") {
                                fin = s;
                                finIci = true;
                                break;
                        }
                        if (quoi == "CHANGE") {
                                ++changements;
                                change = true;
                                etoile = true;
                        } else if (quoi == "CTRL_S") {
                                contenu[cheminCourant] = changements;
                                std::printf("%ld MANUEL %s %ld\n", s, cheminCourant.c_str(), changements);
                                etoile = false;
                                change = false;
                                ecoule = 0;
                        }
                }
                if (finIci)
                        break;

                // Le Tick de la seconde : jamais a la seconde 0.
                if (s >= 1) {
                        ++ecoule;
                        if (change && ecoule >= intervalle) {
                                const std::string secours = cheminCourant + ".auto";
                                contenu[secours] = changements;
                                std::printf("%ld AUTO %s %ld\n", s, secours.c_str(), changements);
                                change = false;
                                ecoule = 0;
                                if (naif) {
                                        cheminCourant = secours;
                                        etoile = false;
                                }
                        }
                }
        }

        const long dansDocument = contenu.count(document) ? contenu[document] : 0;
        long horsDocument = changements - dansDocument;
        if (horsDocument < 0)
                horsDocument = -horsDocument;
        std::printf("FIN %ld\n", fin);
        std::printf("CHEMIN_COURANT %s\n", cheminCourant.c_str());
        std::printf("ETOILE %s\n", etoile ? "OUI" : "NON");
        std::printf("DOCUMENT %ld SUR %ld\n", dansDocument, changements);
        std::printf("HORS_DOCUMENT %ld\n", horsDocument);
        return 0;
}
