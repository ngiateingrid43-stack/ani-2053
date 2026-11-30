#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

struct NkModification {
        std::string nom;
        long lignes = 0;
        long contacts = 0;
        long touchees = 0;
        bool terminee = false;
};

struct NkFichier {
        std::string nom;
        bool neuf = false;
        long precedente = 'f';
};

std::vector<std::string> Couper(const std::string &ligne) {
        std::vector<std::string> mots;
        size_t debut = 0;
        while (debut < ligne.size()) {
                while (debut < ligne.size() && (ligne[debut] == ' ' || ligne[debut] == '\t' ||
                                                 ligne[debut] == '\r' || ligne[debut] == '\n'))
                        ++debut;
                size_t fin = debut;
                while (fin < ligne.size() && ligne[fin] != ' ' && ligne[fin] != '\t' &&
                       ligne[fin] != '\r' && ligne[fin] != '\n')
                        ++fin;
                if (fin > debut)
                        mots.push_back(ligne.substr(debut, fin - debut));
                debut = fin;
        }
        return mots;
}

} // namespace

int main() {
        std::vector<NkModification> modifications;
        NkFichier fichier;
        bool dansFichier = false;

        std::string ligne;
        char tampon[8192];
        while (std::fgets(tampon, sizeof(tampon), stdin) != nullptr) {
                ligne = tampon;
                if (ligne.find_first_not_of(" \t\r\n") == std::string::npos)
                        continue;

                const std::vector<std::string> mots = Couper(ligne);

                if (!mots.empty() && mots[0] == "PATCH") {
                        NkModification m;
                        m.nom = mots.size() > 1 ? mots[1] : std::string();
                        m.terminee = true;
                        modifications.push_back(m);
                        dansFichier = false;
                        continue;
                }

                if (!mots.empty() && mots[0] == "FICHIER" && modifications.size() > 0) {
                        fichier.nom = mots.size() > 1 ? mots[1] : std::string();
                        fichier.neuf = mots.size() > 2 && mots[2] == "NEUF";
                        fichier.precedente = 'f';
                        dansFichier = true;
                        continue;
                }

                if (!dansFichier || modifications.empty())
                        continue;

                NkModification &m = modifications.back();
                const char signe = ligne.empty() ? '\0' : ligne[0];
                if (signe != '+' && signe != '-' && signe != '=')
                        continue;

                if (signe == '+')
                        ++m.lignes;
                if (signe == '-') {
                        ++m.lignes;
                        if (!fichier.neuf)
                                ++m.touchees;
                }

                if (!fichier.neuf && (signe == '+' || signe == '-')) {
                        // Un contact est un bloc de lignes ajoutees ou retirees
                        // qui se suivent sans ligne gardee entre elles.
                        if (fichier.precedente != '+' && fichier.precedente != '-')
                                ++m.contacts;
                }
                fichier.precedente = signe;
        }

        if (modifications.empty()) {
                std::printf("AUCUN\n");
                return 0;
        }

        const NkModification *plusSur = nullptr;
        const NkModification *plusCourt = nullptr;
        for (size_t i = 0; i < modifications.size(); ++i) {
                const NkModification &m = modifications[i];
                const long risque = m.contacts + m.touchees;
                std::printf("%s LIGNES %ld CONTACTS %ld TOUCHEES %ld RISQUE %ld VERDICT %s\n", m.nom.c_str(),
                            m.lignes, m.contacts, m.touchees, risque,
                            m.touchees == 0 ? "AJOUT" : "MODIFICATION");
                if (plusSur == nullptr || risque < plusSur->contacts + plusSur->touchees)
                        plusSur = &m;
                if (plusCourt == nullptr || m.lignes < plusCourt->lignes)
                        plusCourt = &m;
        }

        std::printf("LE_PLUS_SUR %s\n", plusSur->nom.c_str());
        std::printf("LE_PLUS_COURT %s\n", plusCourt->nom.c_str());
        return 0;
}
