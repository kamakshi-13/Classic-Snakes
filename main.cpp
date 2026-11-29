#include <iostream>
#include "Game.h"

int main(int, char**) {
    try {
        Game().run();
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    return 0;
}
