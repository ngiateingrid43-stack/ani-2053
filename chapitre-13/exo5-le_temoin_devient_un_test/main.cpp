#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Test {
        std::string nom;
        std::string flip;
        std::vector<long> image;
};

} // namespace

int main() {
        std::string mot;
        int largeur = 0, hauteur = 0;
        std::cin >> mot >> largeur >> hauteur;

        std::vector<long> texture((size_t)largeur * (size_t)hauteur);
        for (size_t i = 0; i < texture.size(); ++i)
                std::cin >> texture[i];

        int k = 0;
        std::cin >> k;
        std::vector<Test> tests;
        for (int i = 0; i < k; ++i) {
                Test t;
                std::cin >> t.nom >> t.flip;
                t.image.resize((size_t)largeur * (size_t)hauteur);
                for (size_t p = 0; p < t.image.size(); ++p)
                        std::cin >> t.image[p];
                tests.push_back(t);
        }

        long aveugles = 0, echecs = 0;

        for (size_t i = 0; i < tests.size(); ++i) {
                const Test &t = tests[i];
                const bool enX = t.flip.find('X') != std::string::npos;
                const bool enY = t.flip.find('Y') != std::string::npos;

                std::vector<long> attendue(t.image.size());
                for (int y = 0; y < hauteur; ++y)
                        for (int x = 0; x < largeur; ++x) {
                                const int sx = enX ? largeur - 1 - x : x;
                                const int sy = enY ? hauteur - 1 - y : y;
                                attendue[(size_t)y * largeur + x] = texture[(size_t)sy * largeur + sx];
                        }

                int px = -1, py = -1;
                long attendu = 0;
                for (int y = 0; y < hauteur && px < 0; ++y)
                        for (int x = 0; x < largeur && px < 0; ++x)
                                if (attendue[(size_t)y * largeur + x] != texture[(size_t)y * largeur + x]) {
                                        px = x;
                                        py = y;
                                        attendu = attendue[(size_t)y * largeur + x];
                                }

                if (px < 0) {
                        std::printf("%s AVEUGLE\n", t.nom.c_str());
                        ++aveugles;
                        continue;
                }

                long differents = 0;
                for (size_t p = 0; p < attendue.size(); ++p)
                        if (t.image[p] != attendue[p])
                                ++differents;

                if (differents == 0)
                        std::printf("%s PIXEL %d %d ATTENDU %ld OK\n", t.nom.c_str(), px, py, attendu);
                else {
                        std::printf("%s PIXEL %d %d ATTENDU %ld ECHEC %ld\n", t.nom.c_str(), px, py,
                                    attendu, differents);
                        ++echecs;
                }
        }

        std::printf("AVEUGLES %ld\n", aveugles);
        std::printf("ECHECS %ld\n", echecs);
        return 0;
}
