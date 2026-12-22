#include "Game/Enemy.h"
#include "Engine/Constants.h"
#include <cstdlib>

using namespace GameEngine;

namespace
{
    constexpr float SCALE = 4.0f;

    float randomSpeed()
    {
        float speed = 1.0f + std::rand() % 3; // 1..3
        return (std::rand() % 2) ? speed : -speed;
    }
}

Enemy::Enemy(Engine &engine, float x, float y)
    : Sprite(engine, constants::enemy_str, x, y, SCALE), velocityX(randomSpeed()), velocityY(randomSpeed()) {}

void Enemy::tick(Engine &engine)
{
    move(velocityX, velocityY);
    const Hitbox &hitbox = getHitbox();
    if (hitbox.x < 0 || hitbox.x + hitbox.width > engine.getWidth())
    {
        velocityX = -velocityX;
    }
    if (hitbox.y < 0 || hitbox.y + hitbox.height > engine.getHeight() / 2) // enemies stay in the upper half
    {
        velocityY = -velocityY;
    }
}
