#include "NKRenderer/Mesh/NkDAELoader.h"
#include <iostream>

int main() {
    const char *fichiers[] = {"zup.dae", "yup.dae"};
    bool tout = true;
    for (const char *fichier : fichiers) {
        nkentseu::renderer::NkGLTFMeshData modele;
        if (!nkentseu::renderer::LoadDAE(fichier, modele)) {
            std::cout << fichier << " : REFUSE\n";
            tout = false;
            continue;
        }
        std::cout << fichier << " : " << modele.vertices.Size() << " sommets\n";
        for (nkentseu::usize i = 0; i < modele.vertices.Size(); ++i) {
            const auto &p = modele.vertices[i].pos;
            std::cout << '(' << p.x << ", " << p.y << ", " << p.z << ")\n";
        }
        if (modele.vertices.Size() != 3) tout = false;
    }
    return tout ? 0 : 1;
}
