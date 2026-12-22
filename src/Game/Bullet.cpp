#include "Game/Bullet.h"
#include "Game/Enemy.h"
#include "Engine/Constants.h"

using namespace GameEngine;

namespace
{
    constexpr float SPEED = 8.0f;
    constexpr float SCALE = 2.0f;
}

Bullet::Bullet(Engine &eng, float x, float y)
    : Sprite(eng, constants::bullet_str, x, y, SCALE) {}

void Bullet::tick(Engine &eng)
{
    move(0, -SPEED);
    if (getRect().y + getRect().h < 0) // missed, left the screen
        eng.remove(shared_from_this());
}

void Bullet::onCollisionWith(Engine &eng, SpritePtr other)
{
    if (std::dynamic_pointer_cast<Enemy>(other))
    {
        eng.remove(other);
        eng.remove(shared_from_this());
    }
}
