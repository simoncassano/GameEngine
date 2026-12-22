#pragma once
#include "Engine/Sprite.h"

// Spelklass: moves around randomly and bounces off the screen edges.
class Enemy : public GameEngine::Sprite
{
public:
    Enemy(GameEngine::Engine &eng, float x, float y);
    void tick(GameEngine::Engine &eng) override;

private:
    float dx, dy;
};
