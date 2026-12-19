#pragma once
#include <array>

enum Gel { Plain, Orange, Blue };
constexpr float dt = 1.f / 240, gravity = 1000;
constexpr int floorY = 480, ledge = 880, top = 420, radius = 16;

struct Scene {
    std::array<Gel, 28> tiles{};
    float x = -168, y = 55, vx = 0, vy = 0;
    bool running = false, won = false, launched = false;
    float elapsed = 0, padTime = 1;
    int bounces = 0;
};

void step(Scene& s);
void play();

