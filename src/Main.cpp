// Spelet: no SDL headers here, only the engine's API and the game classes
#include "Engine/Engine.h"
#include "Game/Player.h"
#include "Game/Enemy.h"
#include <memory>

using namespace GameEngine;

int main()
{
    Engine eng({.framesPerSecond = 60, .gameName = "Shooter"});

    eng.add(std::make_shared<Player>(eng, eng.getWidth() / 2.0f, eng.getHeight() - 60.0f));
    for (int i = 0; i < 6; i++)
        eng.add(std::make_shared<Enemy>(eng, 60.0f + i * 90.0f, 40.0f + (i % 2) * 60.0f));

    eng.run();
}
