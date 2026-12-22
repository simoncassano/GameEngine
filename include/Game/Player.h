#pragma once
#include "Engine/Sprite.h"

// Spelklass: the figure the user controls. Arrow keys move, space shoots.
class Player : public GameEngine::Sprite
{
public:
    Player(GameEngine::Engine &engine, float x, float y);
    void tick(GameEngine::Engine &engine) override;
    void onKeyDown(GameEngine::Engine &engine, GameEngine::Key key) override;
    void onCollisionWith(GameEngine::Engine &engine, GameEngine::SpritePtr other) override;

};
