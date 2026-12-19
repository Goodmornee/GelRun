#include "Scene.h"
#include <algorithm>
#include <cmath>

void step(Scene& s) {
    if (!s.running) return;

    s.elapsed += dt;
    s.padTime += dt;
    if (s.elapsed < 0.28f) return; // hatch opens
    // Semi-implicit Euler. Positive y points down.
    s.vy += gravity * dt;
    s.y += s.vy * dt;
    s.x += s.vx * dt;

    // Bottom left corner slides along a 3:4 incline.
    if (s.x < radius) {
        float surface = floorY + 0.75f * (s.x - radius);
        if (s.y + radius >= surface) {
            s.y = surface - radius;
            float tangent = 0.8f * s.vx + 0.6f * s.vy;
            tangent -= 0.24f * gravity * 0.8f * dt;
            s.vx = 0.8f * tangent;
            s.vy = 0.6f * tangent;
        }
        return;
    }
    // Resolve side contacts with the room and the raised platform.
    float right = (s.y + radius > top && s.x < ledge) ? float(ledge - radius) : 1120.f - radius;
    if (s.x > right || s.x < radius) {
        s.x = std::clamp(s.x, float(radius), right);
        s.vx *= -0.25f;
    }

    float ground = s.x + radius > ledge ? float(top) : float(floorY);
    if (s.y + radius < ground) return;
    s.y = ground - radius;
    int tile = int(s.x / 40);
    if (tile == 10 || tile == 11) {
        // Reach x = 720 at the same height after one second.
        s.vx = 720 - s.x;
        s.vy = -gravity * 0.5f;
        s.launched = true;
        s.padTime = 0;
        return;
    }
    if (s.tiles[tile] == Blue && s.vy > 40) {
        s.vy *= -0.85f;
        ++s.bounces;
        return;
    }
    s.vy = 0;
    float mu = s.tiles[tile] == Orange ? 0.04f : 1.f;
    float speed = std::max(0.f, std::abs(s.vx) - mu * gravity * dt);
    s.vx = std::copysign(speed, s.vx);
    if (speed == 0) {
        s.running = false;
        s.won = s.x >= 940 && s.x <= 1040;
    }
}

