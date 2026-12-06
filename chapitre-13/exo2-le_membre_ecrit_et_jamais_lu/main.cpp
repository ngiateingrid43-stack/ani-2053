#include <iostream>
#include <string>
#include <vector>

namespace {

struct Membre {
        std::string nom;
        std::string lieuEcriture;
        bool ecrit = false;
        bool lu = false;
};

struct Getter {
        std::string fonction;
        std::string membre;
};

struct Ecriture {
        std::string membre;
        std::string lieu;
};

} // namespace

int main() {
        std::vector<Membre> membres;
        std::vector<Getter> getters;
        std::vector<std::string> gettersAppeles;
        std::vector<Ecriture> ecritures;
        std::vector<std::string> lectures;
        long commentees = 0;

        std::string lieu, genre;
        while (std::cin >> lieu >> genre) {
                if (genre == "COMMENTE") {
                        ++commentees;
                        std::string reste;
                        std::getline(std::cin, reste);
                        continue;
                }
                if (genre == "DECL") {
                        std::string nom;
                        std::cin >> nom;
                        bool connu = false;
                        for (size_t i = 0; i < membres.size(); ++i)
                                if (membres[i].nom == nom)
                                        connu = true;
                        if (!connu) {
                                Membre m;
                                m.nom = nom;
                                membres.push_back(m);
                        }
                } else if (genre == "ECRIT") {
                        Ecriture e;
                        std::cin >> e.membre;
                        e.lieu = lieu;
                        ecritures.push_back(e);
                } else if (genre == "LU") {
                        std::string nom;
                        std::cin >> nom;
                        lectures.push_back(nom);
                } else if (genre == "GETTER") {
                        Getter g;
                        std::cin >> g.fonction >> g.membre;
                        getters.push_back(g);
                } else if (genre == "APPEL") {
                        std::string fonction;
                        std::cin >> fonction;
                        gettersAppeles.push_back(fonction);
                }
        }

        for (size_t i = 0; i < membres.size(); ++i) {
                for (size_t e = 0; e < ecritures.size(); ++e)
                        if (ecritures[e].membre == membres[i].nom && !membres[i].ecrit) {
                                membres[i].ecrit = true;
                                membres[i].lieuEcriture = ecritures[e].lieu;
                        }
                for (size_t l = 0; l < lectures.size(); ++l)
                        if (lectures[l] == membres[i].nom)
                                membres[i].lu = true;
        }

        long morts = 0;
        for (size_t i = 0; i < membres.size(); ++i) {
                const Membre &m = membres[i];
                if (!m.ecrit) {
                        std::printf("%s JAMAIS_ECRIT\n", m.nom.c_str());
                        continue;
                }
                bool vivant = m.lu;
                for (size_t g = 0; !vivant && g < getters.size(); ++g) {
                        if (getters[g].membre != m.nom)
                                continue;
                        for (size_t a = 0; a < gettersAppeles.size(); ++a)
                                if (gettersAppeles[a] == getters[g].fonction)
                                        vivant = true;
                }
                if (vivant)
                        std::printf("%s VIVANT\n", m.nom.c_str());
                else {
                        std::printf("%s MORT %s\n", m.nom.c_str(), m.lieuEcriture.c_str());
                        ++morts;
                }
        }

        std::printf("MORTS %ld\n", morts);
        std::printf("IGNORES %ld\n", commentees);
        return 0;
}
