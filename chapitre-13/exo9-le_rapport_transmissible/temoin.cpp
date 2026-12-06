#include "NKThreading/NkThreadPool.h"
#include "NKThreading/NkSemaphore.h"

#include <cstdio>
#include <string>
#include <vector>

using namespace nkentseu::threading;

namespace {

std::vector<const char *> Essai(bool hauteDAbord) {
        NkThreadPool pool(1u);
        NkSemaphore feu(0u);
        std::vector<const char *> ordre;

        pool.Enqueue([&feu]() { feu.Acquire(); });
        if (hauteDAbord) {
                pool.EnqueuePriority([&ordre]() { ordre.push_back("haute"); }, 2);
                pool.EnqueuePriority([&ordre]() { ordre.push_back("basse"); }, -2);
        } else {
                pool.EnqueuePriority([&ordre]() { ordre.push_back("basse"); }, -2);
                pool.EnqueuePriority([&ordre]() { ordre.push_back("haute"); }, 2);
        }

        (void)feu.Release(1u);
        pool.Join();
        return ordre;
}

} // namespace

int main() {
        const std::vector<const char *> premier = Essai(false);
        const std::vector<const char *> second = Essai(true);

        const bool premierJuste = premier.size() == 2 && premier[0] == std::string("haute");
        const bool secondJuste = second.size() == 2 && second[0] == std::string("haute");

        std::printf("basse soumise en premier : obtenu %s puis %s, attendu haute puis basse %s\n",
                    premier.size() > 0 ? premier[0] : "rien", premier.size() > 1 ? premier[1] : "rien",
                    premierJuste ? "OK" : "ECHEC");
        std::printf("haute soumise en premier : obtenu %s puis %s, attendu haute puis basse %s\n",
                    second.size() > 0 ? second[0] : "rien", second.size() > 1 ? second[1] : "rien",
                    secondJuste ? "OK" : "ECHEC");
        return 0;
}
