#include "Engine/Constants.h"
#include "Engine/Engine.h"
#include "Game/Player.h"
#include "Game/Enemy.h"
#include <memory>

using namespace GameEngine;

int main()
{
    Engine engine({.framesPerSecond = 60, .gameName = "Shooter"});
    engine.setBackground(constants::background_str);

    auto player = std::make_shared<Player>(engine, engine.getWidth() / 2.0f, engine.getHeight() - 60.0f);
    engine.add(player);
    engine.getCamera().follow(player);
    for (int i = 0; i < 6; i++)
    {
        engine.add(std::make_shared<Enemy>(engine, 60.0f + i * 90.0f, 40.0f + (i % 2) * 60.0f));
    }

    engine.run();
}
