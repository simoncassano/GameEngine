#include "Game/Enemy.h"
#include "Engine/Constants.h"
#include <cstdlib>

using namespace GameEngine;

namespace
{
    constexpr float SCALE = 4.0f;

    float randomSpeed()
    {
        float s = 1.0f + std::rand() % 3; // 1..3
        return (std::rand() % 2) ? s : -s;
    }
}

Enemy::Enemy(Engine &eng, float x, float y)
    : Sprite(eng, constants::enemy_str, x, y, SCALE), dx(randomSpeed()), dy(randomSpeed()) {}

void Enemy::tick(Engine &eng)
{
    move(dx, dy);
    const Rect &r = getRect();
    if (r.x < 0 || r.x + r.w > eng.getWidth())
        dx = -dx;
    if (r.y < 0 || r.y + r.h > eng.getHeight() / 2) // enemies stay in the upper half
        dy = -dy;
}
