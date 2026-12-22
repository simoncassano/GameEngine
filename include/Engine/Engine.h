#pragma once
#include <vector>
#include <memory>
#include <string>

// SDL types are only forward-declared so that game code never needs SDL headers
struct SDL_Window;
struct SDL_Renderer;

namespace GameEngine
{
    struct EngineConfig
    {
        int framesPerSecond = 60;
        std::string gameName = "Game";
    };

    // The keys the engine reports to the game (instead of SDL key codes)
    enum class Key { Left, Right, Up, Down, Space, Escape, Other };

    class Sprite;
    typedef std::shared_ptr<Sprite> SpritePtr;

    class Engine
    {
    public:
        explicit Engine(const EngineConfig &config);
        Engine(const Engine &) = delete;
        Engine &operator=(const Engine &) = delete;
        ~Engine();

        void add(SpritePtr spr);
        void remove(SpritePtr spr);
        void run();
        void quit() { running = false; }

        bool isKeyDown(Key key) const;
        int getWidth() const;
        int getHeight() const;

        SDL_Renderer *getRen() const { return ren; } // used internally by Sprite

    private:
        int framesPerSecond;
        bool running = false;
        SDL_Window *win = nullptr;
        SDL_Renderer *ren = nullptr;
        std::vector<SpritePtr> sprites, added, removed;
    };
}
