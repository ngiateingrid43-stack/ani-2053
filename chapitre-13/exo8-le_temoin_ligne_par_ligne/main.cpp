#include <algorithm>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>

namespace {

struct Ligne {
        int numero = 0;
        std::string auteur;
        std::vector<int> dependances;
        std::string texte;
        bool gardee = true;
};

} // namespace

int main() {
        std::string mot;
        int r = 0;
        if (!(std::cin >> mot) || mot != "DEFAUT")
                return 0;
        std::cin >> r;
        std::vector<int> defaut(r);
        for (int i = 0; i < r; ++i)
                std::cin >> defaut[i];

        int n = 0;
        std::cin >> n;
        std::vector<Ligne> lignes;
        for (int i = 0; i < n; ++i) {
                Ligne l;
                int d = 0;
                std::cin >> l.numero >> l.auteur >> d;
                for (int k = 0; k < d; ++k) {
                        int dep = 0;
                        std::cin >> dep;
                        l.dependances.push_back(dep);
                }
                std::string reste;
                std::getline(std::cin, reste);
                while (!reste.empty() && reste[0] == ' ')
                        reste.erase(0, 1);
                l.texte = reste;
                lignes.push_back(l);
        }

        long essais = 0, refus = 0;
        std::vector<int> decisives;

        for (int i = n - 1; i >= 0; --i) {
                ++essais;
                lignes[(size_t)i].gardee = false;

                bool compile = true;
                for (int k = 0; k < n && compile; ++k) {
                        if (!lignes[(size_t)k].gardee)
                                continue;
                        for (size_t d = 0; d < lignes[(size_t)k].dependances.size(); ++d) {
                                const int dep = lignes[(size_t)k].dependances[d];
                                if (dep >= 1 && dep <= n && !lignes[(size_t)dep - 1].gardee)
                                        compile = false;
                        }
                }

                if (!compile) {
                        lignes[(size_t)i].gardee = true;
                        ++refus;
                        continue;
                }

                bool defautPresent = true;
                for (int k = 0; k < r; ++k) {
                        const int numero = defaut[(size_t)k];
                        if (numero == lignes[(size_t)i].numero) {
                                defautPresent = false;
                                continue;
                        }
                        if (numero >= 1 && numero <= n && !lignes[(size_t)numero - 1].gardee)
                                defautPresent = false;
                }
                if (!defautPresent) {
                        lignes[(size_t)i].gardee = true;
                        decisives.push_back(lignes[(size_t)i].numero);
                }
        }

        std::sort(decisives.begin(), decisives.end());

        long gardees = 0;
        for (int i = 0; i < n; ++i) {
                if (!lignes[(size_t)i].gardee)
                        continue;
                ++gardees;
                std::printf("%d %s\n", lignes[(size_t)i].numero, lignes[(size_t)i].texte.c_str());
        }

        std::printf("LIGNES %ld\n", gardees);
        std::printf("ESSAIS %ld\n", essais);
        std::printf("REFUS %ld\n", refus);
        std::printf("DECISIVES");
        int plusPetiteApp = 0;
        for (size_t i = 0; i < decisives.size(); ++i) {
                std::printf(" %d", decisives[i]);
                if (lignes[(size_t)decisives[i] - 1].auteur == "APP" &&
                    (plusPetiteApp == 0 || decisives[i] < plusPetiteApp))
                        plusPetiteApp = decisives[i];
        }
        std::printf("\n");
        if (plusPetiteApp > 0)
                std::printf("VERDICT REGARDEZ_LIGNE %d\n", plusPetiteApp);
        else
                std::printf("VERDICT TEMOIN_A_ENVOYER\n");
        return 0;
}
