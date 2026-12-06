#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Defaut {
        std::string nom;
        bool arrive = false;
        bool lu = false;
        std::string ailleurs;
        bool temoin = false;
};

} // namespace

int main() {
        long couts[4] = {0, 0, 0, 0};
        std::string mot;
        if (!(std::cin >> mot) || mot != "COUTS")
                return 0;
        for (int i = 0; i < 4; ++i)
                std::cin >> couts[i];

        int n = 0;
        std::cin >> n;
        std::vector<Defaut> defauts;
        for (int i = 0; i < n; ++i) {
                Defaut d;
                std::string e1, arrive, e2, lu, e3, ailleurs, e4, temoin;
                std::cin >> d.nom >> e1 >> arrive >> e2 >> lu >> e3 >> ailleurs >> e4 >> temoin;
                d.arrive = arrive == "OUI";
                d.lu = lu == "OUI";
                d.ailleurs = ailleurs;
                d.temoin = temoin == "REPRODUIT";
                defauts.push_back(d);
        }

        long chezVous = 0, enDessous = 0, minutes = 0;
        std::vector<std::string> plusDuneHeure;

        for (size_t i = 0; i < defauts.size(); ++i) {
                const Defaut &d = defauts[i];
                int questions = 0;
                bool fond = false;
                long passe = 0;

                questions = 1;
                passe = couts[0];
                if (!d.arrive) {
                        fond = false;
                } else {
                        questions = 2;
                        passe += couts[1];
                        if (!d.lu) {
                                fond = true;
                        } else {
                                questions = 3;
                                passe += couts[2];
                                if (d.ailleurs == "ECHOUE") {
                                        fond = true;
                                } else {
                                        questions = 4;
                                        passe += couts[3];
                                        fond = d.temoin;
                                }
                        }
                }

                std::printf("%s %s %d %ld\n", d.nom.c_str(), fond ? "EN_DESSOUS" : "CHEZ_VOUS",
                            questions, passe);
                if (fond)
                        ++enDessous;
                else
                        ++chezVous;
                minutes += passe;
                if (passe > 60)
                        plusDuneHeure.push_back(d.nom);
        }

        std::printf("CHEZ_VOUS %ld\n", chezVous);
        std::printf("EN_DESSOUS %ld\n", enDessous);
        std::printf("MINUTES %ld\n", minutes);
        std::printf("PLUS_D_UNE_HEURE");
        if (plusDuneHeure.empty())
                std::printf(" AUCUN");
        for (size_t i = 0; i < plusDuneHeure.size(); ++i)
                std::printf(" %s", plusDuneHeure[i].c_str());
        std::printf("\n");
        return 0;
}
