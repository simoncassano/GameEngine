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

Player::Player(Engine &eng, float x, float y)
    : Sprite(eng, constants::player_str, x, y, SCALE) {}

void Player::tick(Engine &eng)
{
    float dx = 0, dy = 0;
    if (eng.isKeyDown(Key::Left))  dx -= SPEED;
    if (eng.isKeyDown(Key::Right)) dx += SPEED;
    if (eng.isKeyDown(Key::Up))    dy -= SPEED;
    if (eng.isKeyDown(Key::Down))  dy += SPEED;

    const Rect &r = getRect();
    setPosition(std::clamp(r.x + dx, 0.0f, eng.getWidth() - r.w),
                std::clamp(r.y + dy, 0.0f, eng.getHeight() - r.h));
}

void Player::onKeyDown(Engine &eng, Key key)
{
    if (key == Key::Space)
    {
        const Rect &r = getRect();
        eng.add(std::make_shared<Bullet>(eng, r.x + r.w / 2, r.y));
    }
    else if (key == Key::Escape)
        eng.quit();
}

void Player::onCollisionWith(Engine &eng, SpritePtr other)
{
    if (std::dynamic_pointer_cast<Enemy>(other))
        eng.quit(); // game over
}
