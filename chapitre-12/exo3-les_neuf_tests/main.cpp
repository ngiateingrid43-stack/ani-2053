#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

enum Faute {
        SANS_SALETE = 1 << 0,
        DEPUIS_MODIF = 1 << 1,
        SAVED_GARDE_TEMPS = 1 << 2,
        SAVED_GARDE_SALETE = 1 << 3,
        STRICT = 1 << 4,
        ZERO_IGNORE = 1 << 5,
        NEGATIF_COMPTE = 1 << 6,
        SECOURS_EST_DOC = 1 << 7,
        SECOURS_FIXE = 1 << 8,
        SANS_NOM_VIDE = 1 << 9
};

// Meme decision que NkRefAutosave, avec une consigne contredite par faute.
class NkVariante {
      public:
        explicit NkVariante(int fautes) : m_fautes(fautes) {}

        void Touch() {
                m_change = true;
                if (m_fautes & DEPUIS_MODIF)
                        m_ecoule = 0;
        }

        bool Tick(long d) {
                if (m_fautes & ZERO_IGNORE) {
                        if (d <= 0)
                                return false;
                        m_ecoule += d;
                } else if (d > 0) {
                        m_ecoule += d;
                } else if (m_fautes & NEGATIF_COMPTE) {
                        m_ecoule += d;
                }
                if (m_fautes & SANS_SALETE)
                        return m_ecoule >= m_intervalle;
                if (m_fautes & STRICT)
                        return m_change && m_ecoule > m_intervalle;
                return m_change && m_ecoule >= m_intervalle;
        }

        // Une faute ne retire qu'une des deux remises a zero : garder le temps
        // et garder la salete sont deux fautes differentes, qui ne s'annulent pas.
        void Saved() {
                if (m_fautes & SAVED_GARDE_SALETE) {
                        m_ecoule = 0;
                        return;
                }
                m_change = false;
                if (m_fautes & SAVED_GARDE_TEMPS)
                        return;
                m_ecoule = 0;
        }

        std::string Secours(const std::string &document) const {
                if (m_fautes & SECOURS_EST_DOC)
                        return document;
                if (m_fautes & SECOURS_FIXE)
                        return "secours.nkref.auto";
                if (m_fautes & SANS_NOM_VIDE)
                        return document.empty() ? std::string() : document + ".auto";
                if (document.empty())
                        return "planche-sans-nom.nkref.auto";
                return document + ".auto";
        }

        void SetIntervalle(long intervalle) { m_intervalle = intervalle; }

      private:
        int m_fautes = 0;
        long m_intervalle = 60;
        long m_ecoule = 0;
        bool m_change = false;
};

bool JamaisVrai(NkVariante &v, long k) {
        for (long i = 0; i < k; ++i)
                if (v.Tick(1))
                        return false;
        return true;
}

void Attendre(NkVariante &v, long k) {
        for (long i = 0; i < k; ++i)
                v.Tick(1);
}

// 1. sans modification, aucune sauvegarde (I = 60)
bool Test1(int f) {
        NkVariante v(f);
        return JamaisVrai(v, 3600);
}

// 2. une modification n'est pas sauvee avant l'intervalle
bool Test2(int f) {
        NkVariante v(f);
        v.Touch();
        return JamaisVrai(v, 59);
}

// 3. la modification est sauvee a l'intervalle
bool Test3(int f) {
        NkVariante v(f);
        v.Touch();
        Attendre(v, 59);
        return v.Tick(1);
}

// 4. apres une sauvegarde, plus rien sans modification
bool Test4(int f) {
        NkVariante v(f);
        v.Touch();
        Attendre(v, 60);
        v.Saved();
        return JamaisVrai(v, 120);
}

// 5. apres une longue attente, la modification est sauvee au Tick suivant,
//    meme si ce Tick n'avance pas le temps
bool Test5(int f) {
        NkVariante v(f);
        JamaisVrai(v, 3600);
        v.Touch();
        return v.Tick(0);
}

// 6. Saved() annule une sauvegarde en attente (I = 10)
bool Test6(int f) {
        NkVariante v(f);
        v.SetIntervalle(10);
        v.Touch();
        v.Saved();
        return JamaisVrai(v, 100);
}

// 7. le secours n'est pas le document
bool Test7(int f) {
        NkVariante v(f);
        return v.Secours("D:/planches/personnages.nkref") != "D:/planches/personnages.nkref";
}

// 8. le secours commence par le chemin du document
bool Test8(int f) {
        NkVariante v(f);
        const std::string document = "D:/planches/personnages.nkref";
        const std::string secours = v.Secours(document);
        return secours.size() >= document.size() && secours.compare(0, document.size(), document) == 0;
}

// 9. une planche sans nom a quand meme un secours
bool Test9(int f) {
        NkVariante v(f);
        return !v.Secours("").empty();
}

int FautesDe(const std::vector<std::string> &mots) {
        static const struct {
                const char *nom;
                int valeur;
        } table[] = {{"SANS_SALETE", SANS_SALETE},
                     {"DEPUIS_MODIF", DEPUIS_MODIF},
                     {"SAVED_GARDE_TEMPS", SAVED_GARDE_TEMPS},
                     {"SAVED_GARDE_SALETE", SAVED_GARDE_SALETE},
                     {"STRICT", STRICT},
                     {"ZERO_IGNORE", ZERO_IGNORE},
                     {"NEGATIF_COMPTE", NEGATIF_COMPTE},
                     {"SECOURS_EST_DOC", SECOURS_EST_DOC},
                     {"SECOURS_FIXE", SECOURS_FIXE},
                     {"SANS_NOM_VIDE", SANS_NOM_VIDE}};
        int fautes = 0;
        for (size_t i = 0; i < mots.size(); ++i)
                for (size_t k = 0; k < sizeof(table) / sizeof(table[0]); ++k)
                        if (mots[i] == table[k].nom)
                                fautes |= table[k].valeur;
        return fautes;
}

bool EstBlanc(char c) { return c == ' ' || c == '\t' || c == '\r' || c == '\n'; }

void Couper(const std::string &ligne, std::vector<std::string> &mots) {
        mots.clear();
        size_t debut = 0;
        while (debut < ligne.size()) {
                while (debut < ligne.size() && EstBlanc(ligne[debut]))
                        ++debut;
                size_t fin = debut;
                while (fin < ligne.size() && !EstBlanc(ligne[fin]))
                        ++fin;
                if (fin > debut)
                        mots.push_back(ligne.substr(debut, fin - debut));
                debut = fin;
        }
}

} // namespace

int main() {
        std::vector<std::string> variantes;
        std::vector<bool> saine;
        std::vector<int> fautes;

        std::string ligne;
        char tampon[4096];
        while (std::fgets(tampon, sizeof(tampon), stdin) != nullptr) {
                ligne = tampon;
                std::vector<std::string> mots;
                Couper(ligne, mots);
                if (mots.empty())
                        continue;
                bool aucun = false;
                for (size_t i = 1; i < mots.size(); ++i)
                        if (mots[i] == "AUCUN")
                                aucun = true;
                variantes.push_back(mots[0]);
                saine.push_back(aucun);
                fautes.push_back(aucun ? 0 : FautesDe(std::vector<std::string>(mots.begin() + 1, mots.end())));
        }

        bool (*const tests[])(int) = {Test1, Test2, Test3, Test4, Test5, Test6, Test7, Test8, Test9};

        long detectes = 0, nonDetectes = 0;
        std::vector<std::string> angleMort;

        for (size_t i = 0; i < variantes.size(); ++i) {
                std::vector<int> echoues;
                for (int t = 0; t < 9; ++t)
                        if (!tests[t](fautes[i]))
                                echoues.push_back(t + 1);

                if (echoues.empty()) {
                        std::printf("%s PASSE\n", variantes[i].c_str());
                        if (!saine[i]) {
                                ++nonDetectes;
                                angleMort.push_back(variantes[i]);
                        }
                } else {
                        std::printf("%s ECHOUE", variantes[i].c_str());
                        for (size_t k = 0; k < echoues.size(); ++k)
                                std::printf(" %d", echoues[k]);
                        std::printf("\n");
                        if (!saine[i])
                                ++detectes;
                }
        }

        std::printf("DETECTES %ld\n", detectes);
        std::printf("NON_DETECTES %ld\n", nonDetectes);
        std::printf("ANGLE_MORT");
        if (angleMort.empty())
                std::printf(" AUCUN");
        else
                for (size_t i = 0; i < angleMort.size(); ++i)
                        std::printf(" %s", angleMort[i].c_str());
        std::printf("\n");
        return 0;
}
