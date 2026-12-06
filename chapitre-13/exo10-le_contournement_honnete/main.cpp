#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Defaut {
        std::string nom;
        bool droit = false;
        bool temoin = false;
        std::string genre;
        bool conception = false;
        long correction = 0;
        long livraison = 0;
        long fichiers = 0;
        bool commentaire = false;
        bool reversible = false;
        bool retrait = false;
};

} // namespace

int main() {
        int n = 0;
        std::cin >> n;
        std::vector<Defaut> defauts;
        for (int i = 0; i < n; ++i) {
                Defaut d;
                std::string etiquette, droit, temoin, commentaire, reversible, retrait;
                std::cin >> d.nom;
                std::cin >> etiquette >> droit;
                std::cin >> etiquette >> temoin;
                std::cin >> etiquette >> d.genre;
                std::cin >> etiquette >> d.correction;
                std::cin >> etiquette >> d.livraison;
                std::cin >> etiquette >> d.fichiers;
                std::cin >> etiquette >> commentaire;
                std::cin >> etiquette >> reversible;
                std::cin >> etiquette >> retrait;
                d.droit = droit == "OUI";
                d.temoin = temoin == "OUI";
                d.commentaire = commentaire == "OUI";
                d.reversible = reversible == "OUI";
                d.retrait = retrait == "OUI";
                d.conception = d.genre == "CONCEPTION";
                defauts.push_back(d);
        }

        long descendre = 0, contourner = 0, chercher = 0, honnetes = 0;

        for (size_t i = 0; i < defauts.size(); ++i) {
                const Defaut &d = defauts[i];

                bool contourne = false;
                const char *decision = nullptr;
                if (!d.droit) {
                        contourne = true;
                        decision = "CONTOURNER";
                } else if (!d.temoin) {
                        decision = "CHERCHER";
                        ++chercher;
                } else if (d.correction > d.livraison) {
                        contourne = true;
                        decision = "CONTOURNER_ET_TICKET";
                } else {
                        decision = "DESCENDRE";
                        ++descendre;
                }

                std::printf("%s %s", d.nom.c_str(), decision);

                if (contourne) {
                        ++contourner;
                        const char *qualite = "HONNETE";
                        if (!d.commentaire)
                                qualite = "SILENCIEUX";
                        else if (d.fichiers > 1 || !d.reversible)
                                qualite = "DEUXIEME_COUCHE";
                        else if (!d.retrait)
                                qualite = "SANS_RETRAIT";
                        if (std::string(qualite) == "HONNETE")
                                ++honnetes;
                        std::printf(" %s", qualite);
                }
                if (d.conception && std::string(decision) != "CHERCHER")
                        std::printf(" ANNONCER");
                std::printf("\n");
        }

        std::printf("DESCENDRE %ld\n", descendre);
        std::printf("CONTOURNER %ld\n", contourner);
        std::printf("CHERCHER %ld\n", chercher);
        std::printf("HONNETES %ld\n", honnetes);
        return 0;
}
