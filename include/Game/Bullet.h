#pragma once
#include "Engine/Sprite.h"

// Spelklass: fired by the Player, flies upward, destroys an Enemy it hits.
class Bullet : public GameEngine::Sprite
{
public:
    Bullet(GameEngine::Engine &engine, float x, float y, GameEngine::Direction direction);
    void tick(GameEngine::Engine &engine) override;
    void onCollisionWith(GameEngine::Engine &engine, GameEngine::SpritePtr other) override;
};
