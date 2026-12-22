#pragma once
#include "Engine/Sprite.h"

// Spelklass: fired by the Player, flies upward, destroys an Enemy it hits.
class Bullet : public GameEngine::Sprite
{
public:
    Bullet(GameEngine::Engine &eng, float x, float y);
    void tick(GameEngine::Engine &eng) override;
    void onCollisionWith(GameEngine::Engine &eng, GameEngine::SpritePtr other) override;
};
