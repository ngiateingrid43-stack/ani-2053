#pragma once
#include "NkRef/NkRefBoard.h"
#include <deque>

namespace nkref {
class NkRefHistorique {
    struct Etat {
        NkVector<NkRefItem> items;
        int32 active;
    };
    std::deque<Etat> passes, futurs;
    usize profondeur;
    int32 dernierGeste = 0;
    static Etat Copier(const NkRefBoard &p) { return {p.items, p.active}; }
    static void Restaurer(NkRefBoard &p, const Etat &e) { p.items = e.items; p.active = e.active; }
public:
    explicit NkRefHistorique(usize limite = 50) : profondeur(limite) {}
    void Avant(const NkRefBoard &p, int32 geste = 0) {
        if (geste != 0 && geste == dernierGeste && !passes.empty()) return;
        dernierGeste = geste;
        futurs.clear();
        if (profondeur == 0) return;
        passes.push_back(Copier(p));
        if (passes.size() > profondeur) passes.pop_front();
    }
    void FinDuGeste() { dernierGeste = 0; }
    bool PeutAnnuler() const { return !passes.empty(); }
    bool PeutRefaire() const { return !futurs.empty(); }
    bool Annuler(NkRefBoard &p) {
        if (passes.empty()) return false;
        futurs.push_back(Copier(p));
        Restaurer(p, passes.back());
        passes.pop_back();
        dernierGeste = 0;
        return true;
    }
    bool Refaire(NkRefBoard &p) {
        dernierGeste = 0;
        if (futurs.empty()) return false;
        passes.push_back(Copier(p));
        Restaurer(p, futurs.back());
        futurs.pop_back();
        return true;
    }
    void Vider() { passes.clear(); futurs.clear(); dernierGeste = 0; }
};
}
