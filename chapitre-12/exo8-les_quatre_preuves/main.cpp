#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

const long kCoutCompilation = 30;
const long kCoutTests = 60;
const long kCoutCaptures = 180;
const long kCoutUsage = 600;

} // namespace

int main() {
        long avertissementsAvant = 0, avertissementsApres = 0;
        long totalTests = 0, echecsTests = 0;
        long hauteur = 0, largeur = 0;
        std::vector<std::string> avant, apres;
        bool usageRas = true;

        char mot[256];
        while (std::scanf("%255s", mot) == 1) {
                if (std::strcmp(mot, "AVERTISSEMENTS") == 0) {
                        std::scanf("%ld %ld", &avertissementsAvant, &avertissementsApres);
                } else if (std::strcmp(mot, "TESTS") == 0) {
                        std::scanf("%ld %ld", &totalTests, &echecsTests);
                } else if (std::strcmp(mot, "CAPTURES") == 0) {
                        std::scanf("%ld %ld", &hauteur, &largeur);
                        if (hauteur < 1)
                                hauteur = 1;
                        if (largeur < 1)
                                largeur = 1;
                        char tampon[8192];
                        for (long i = 0; i < hauteur; ++i) {
                                if (std::scanf("%8191s", tampon) != 1)
                                        break;
                                avant.push_back(tampon);
                        }
                        for (long i = 0; i < hauteur; ++i) {
                                if (std::scanf("%8191s", tampon) != 1)
                                        break;
                                apres.push_back(tampon);
                        }
                } else if (std::strcmp(mot, "USAGE") == 0) {
                        char etat[64];
                        if (std::scanf("%63s", etat) == 1)
                                usageRas = std::strcmp(etat, "RAS") == 0;
                }
        }

        long cout = 0;
        long preuveTombee = 0;

        std::printf("1 COMPILATION ");
        if (avertissementsApres <= avertissementsAvant)
                std::printf("OK\n");
        else {
                std::printf("ECHEC +%ld\n", avertissementsApres - avertissementsAvant);
                preuveTombee = 1;
        }
        cout += kCoutCompilation;

        std::printf("2 TESTS ");
        if (preuveTombee != 0)
                std::printf("NON_JOUEE\n");
        else if (totalTests <= 0) {
                std::printf("ECHEC AUCUN_TEST\n");
                preuveTombee = 2;
                cout += kCoutTests;
        } else if (echecsTests > 0) {
                std::printf("ECHEC %ld\n", echecsTests);
                preuveTombee = 2;
                cout += kCoutTests;
        } else {
                std::printf("OK %ld\n", totalTests);
                cout += kCoutTests;
        }

        std::printf("3 CAPTURES ");
        if (preuveTombee != 0)
                std::printf("NON_JOUEE\n");
        else {
                long differentes = 0;
                long ligneEcart = 0, colonneEcart = 0;
                for (long i = 0; i < hauteur; ++i) {
                        const std::string &ligneAvant = i < static_cast<long>(avant.size()) ? avant[i] : std::string();
                        const std::string &ligneApres = i < static_cast<long>(apres.size()) ? apres[i] : std::string();
                        for (long j = 0; j < largeur; ++j) {
                                const char a = j < static_cast<long>(ligneAvant.size()) ? ligneAvant[j] : '\0';
                                const char b = j < static_cast<long>(ligneApres.size()) ? ligneApres[j] : '\0';
                                if (a == b)
                                        continue;
                                ++differentes;
                                if (differentes == 1) {
                                        ligneEcart = i + 1;
                                        colonneEcart = j + 1;
                                }
                        }
                }
                if (differentes == 0)
                        std::printf("OK\n");
                else {
                        std::printf("ECHEC %ld %ld %ld\n", differentes, ligneEcart, colonneEcart);
                        preuveTombee = 3;
                }
                cout += kCoutCaptures;
        }

        std::printf("4 USAGE ");
        if (preuveTombee != 0)
                std::printf("NON_JOUEE\n");
        else if (usageRas) {
                std::printf("OK\n");
                cout += kCoutUsage;
        } else {
                std::printf("ECHEC\n");
                preuveTombee = 4;
                cout += kCoutUsage;
        }

        std::printf("COUT %ld\n", cout);
        if (preuveTombee == 0)
                std::printf("VERDICT RIEN_CASSE\n");
        else
                std::printf("VERDICT CASSE %ld\n", preuveTombee);
        return 0;
}
