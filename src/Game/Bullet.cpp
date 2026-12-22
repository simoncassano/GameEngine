#include "Game/Bullet.h"
#include "Game/Enemy.h"
#include "Engine/Constants.h"

using namespace GameEngine;

namespace
{
    constexpr float SPEED = 8.0f;
    constexpr float SCALE = 2.0f;
}

Bullet::Bullet(Engine &engine, float x, float y, Direction direction)
    : Sprite(engine, constants::bullet_str, x, y, SCALE) 
    {
        setDirection(direction);
    }

void Bullet::tick(Engine &engine)
{
    switch (getDirection())
    {
    case Direction::RIGHT: move(SPEED, 0);  break;
    case Direction::LEFT:  move(-SPEED, 0); break;
    case Direction::UP:    move(0, -SPEED); break;
    case Direction::DOWN:  move(0, SPEED);  break;
    }

    if (isOffScreen(engine)){
        engine.remove(shared_from_this());
    }
}

void Bullet::onCollisionWith(Engine &engine, SpritePtr other)
{
    if (std::dynamic_pointer_cast<Enemy>(other))
    {
        engine.remove(other);
        engine.remove(shared_from_this());
    }
}
