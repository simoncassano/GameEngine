#pragma once
#include <SDL3/SDL.h>
#include <vector>
#include <memory>
#include "Constants.h"
namespace cnts = constants;
namespace GameEngine
{
     struct EngineConfig{
        int framesPerSecond = 60;
        std::string gameName = "Game";
    };

    class Sprite;
    typedef std::shared_ptr<Sprite> SpritePtr;

    class Engine
    {
    public:
        explicit Engine(const EngineConfig& config);
        Engine(const Engine&) = delete;
        Engine& operator=(const Engine&) = delete;
        ~Engine();
        SDL_Renderer *getRen() const { return ren; }
        SDL_Window *getWin() const { return win; }
        void add(SpritePtr spr);
        void remove(SpritePtr spr);
        void run();

    private:
        int framesPerSecond;
        SDL_Window *win;
        SDL_Renderer *ren;
        std::vector<SpritePtr> sprites, added, removed;
    };
}

