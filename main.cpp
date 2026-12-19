#include "Scene.h"
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    if (argc < 2 || std::string(argv[1]) != "--test") {
        play();
        return 0;
    }
    for (int mode = 0; mode < 3; ++mode) {
        Scene s;
        if (mode >= 1) for (int i = 0; i < 10; ++i) s.tiles[i] = Orange;
        if (mode == 2) s.tiles[17] = s.tiles[18] = Blue;
        s.running = true;
        for (int i = 0; i < 2400 && s.running; ++i) step(s);
        std::cout << mode << " x=" << s.x << " pad=" << s.launched
                  << " bounce=" << s.bounces << " win=" << s.won << '\n';
        if (s.running || s.launched != (mode > 0) || s.won != (mode == 2)) return 1;
    }
}

