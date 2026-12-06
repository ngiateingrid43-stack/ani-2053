#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Sprite {
        std::string nom;
        long x = 0, y = 0, l = 0, h = 0;
        int fx = 0, fy = 0;
};

} // namespace

int main() {
        std::string mot;
        bool corrige = false;
        if (std::cin >> mot && mot == "MOTEUR") {
                std::string etat;
                std::cin >> etat;
                corrige = etat == "AVEC_CORRECTION";
        }

        int n = 0;
        std::cin >> n;
        std::vector<Sprite> sprites;
        for (int i = 0; i < n; ++i) {
                Sprite s;
                std::cin >> s.nom >> s.x >> s.y >> s.l >> s.h >> s.fx >> s.fy;
                sprites.push_back(s);
        }

        long echecs = 0, aveugles = 0;

        for (size_t i = 0; i < sprites.size(); ++i) {
                const Sprite &s = sprites[i];

                long u0 = s.x, v0 = s.y, u1 = s.x + s.l, v1 = s.y + s.h;
                if (s.fx) {
                        u0 = s.x + s.l;
                        u1 = s.x;
                }
                if (s.fy) {
                        v0 = s.y + s.h;
                        v1 = s.y;
                }

                long mu0 = s.x, mv0 = s.y, mu1 = s.x + s.l, mv1 = s.y + s.h;
                if (corrige) {
                        mu0 = u0;
                        mv0 = v0;
                        mu1 = u1;
                        mv1 = v1;
                }

                bool verrouille = s.fx != 0 || s.fy != 0;
                bool juste = u0 == mu0 && v0 == mv0 && u1 == mu1 && v1 == mv1;
                const char *verdict = "AVEUGLE";
                if (verrouille)
                        verdict = juste ? "OK" : "ECHEC";
                else if (!juste)
                        verdict = "ECHEC";

                if (!verrouille)
                        ++aveugles;
                else if (!juste)
                        ++echecs;

                std::printf("%s %ld %ld %ld %ld %s\n", s.nom.c_str(), mu0, mv0, mu1, mv1, verdict);
        }

        std::printf("ECHECS %ld\n", echecs);
        std::printf("AVEUGLES %ld\n", aveugles);
        std::printf("DEFAUT_PROUVE %s\n", echecs > 0 ? "OUI" : "NON");
        return 0;
}
