#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Objet {
        std::string nom;
        std::string genre;
        long x = 0, y = 0;
};

} // namespace

int main() {
        std::string mot;
        long largeur = 0, hauteur = 0;
        std::cin >> mot >> largeur >> hauteur;

        long cx = 0, cy = 0, zoom = 1;
        std::cin >> mot >> cx >> cy >> mot >> zoom;

        int n = 0;
        std::cin >> n;
        std::vector<Objet> objets;
        for (int i = 0; i < n; ++i) {
                Objet o;
                std::cin >> o.nom >> o.genre >> o.x >> o.y;
                objets.push_back(o);
        }

        const long moitieL = largeur / 2;
        const long moitieH = hauteur / 2;

        long repares = 0, casses = 0, intacts = 0;

        for (size_t i = 0; i < objets.size(); ++i) {
                const Objet &o = objets[i];

                long donneX = o.x, donneY = o.y;
                if (o.genre == "MAIN")
                        donneX = (o.x - cx) * zoom + moitieL, donneY = (o.y - cy) * zoom + moitieH;

                long vouluX = o.x, vouluY = o.y;
                if (o.genre == "MONDE" || o.genre == "MAIN")
                        vouluX = (o.x - cx) * zoom + moitieL, vouluY = (o.y - cy) * zoom + moitieH;

                const long avantX = donneX, avantY = donneY;
                const long apresX = (donneX - cx) * zoom + moitieL;
                const long apresY = (donneY - cy) * zoom + moitieH;

                const bool justeAvant = avantX == vouluX && avantY == vouluY;
                const bool justeApres = apresX == vouluX && apresY == vouluY;

                const char *statut = "CASSE";
                if (justeAvant && justeApres) {
                        statut = "INTACT";
                        ++intacts;
                } else if (justeApres) {
                        statut = "REPARE";
                        ++repares;
                } else {
                        ++casses;
                }

                std::printf("%s AVANT %ld %ld APRES %ld %ld %s\n", o.nom.c_str(), avantX, avantY, apresX,
                            apresY, statut);
        }

        std::printf("REPARES %ld\n", repares);
        std::printf("CASSES %ld\n", casses);
        std::printf("INTACTS %ld\n", intacts);
        return 0;
}
