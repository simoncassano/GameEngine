#pragma once
#include "Engine/Sprite.h"

// Spelklass: moves around randomly and bounces off the screen edges.
class Enemy : public GameEngine::Sprite
{
public:
    Enemy(GameEngine::Engine &engine, float x, float y);
    void tick(GameEngine::Engine &engine) override;

private:
    float velocityX, velocityY;
};
