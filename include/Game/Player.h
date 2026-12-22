#pragma once
#include "Engine/Sprite.h"

// Spelklass: the figure the user controls. Arrow keys move, space shoots.
class Player : public GameEngine::Sprite
{
public:
    Player(GameEngine::Engine &eng, float x, float y);
    void tick(GameEngine::Engine &eng) override;
    void onKeyDown(GameEngine::Engine &eng, GameEngine::Key key) override;
    void onCollisionWith(GameEngine::Engine &eng, GameEngine::SpritePtr other) override;
};
