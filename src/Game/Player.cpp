#include "Game/Player.h"
#include "Game/Bullet.h"
#include "Game/Enemy.h"
#include "Engine/Constants.h"
#include <algorithm>

using namespace GameEngine;

namespace
{
    constexpr float SPEED = 4.0f;
    constexpr float SCALE = 4.0f;
}

Player::Player(Engine &engine, float x, float y)
    : Sprite(engine, constants::player_str, x, y, SCALE) {}

void Player::tick(Engine &engine)
{
    float dx = 0, dy = 0;
    if (engine.isKeyDown(Key::Left))
    {
        dx -= SPEED;
        setDirection(Direction::LEFT);
    }
    if (engine.isKeyDown(Key::Right))
    {
        dx += SPEED;
        setDirection(Direction::RIGHT);
    }
    if (engine.isKeyDown(Key::Up))
    {
        dy -= SPEED;
        setDirection(Direction::UP);
    }
    if (engine.isKeyDown(Key::Down))
    {
        dy += SPEED;
        setDirection(Direction::DOWN);
    }

    const Hitbox &hitbox = getHitbox();
    setPosition(std::clamp(hitbox.x + dx, 0.0f, engine.getWidth() - hitbox.width),
                std::clamp(hitbox.y + dy, 0.0f, engine.getHeight() - hitbox.height));
}

void Player::onKeyDown(Engine &engine, Key key)
{
    if (key == Key::Space)
    {
        const Hitbox &hitbox = getHitbox();
        engine.add(std::make_shared<Bullet>(engine, hitbox.x + hitbox.width / 2, hitbox.y + hitbox.height / 2, getDirection()));
    }
    else if (key == Key::Escape)
    {
        engine.quit();
    }
}

void Player::onCollisionWith(Engine &engine, SpritePtr other)
{
    if (std::dynamic_pointer_cast<Enemy>(other))
    {
        engine.quit();
    }
}
