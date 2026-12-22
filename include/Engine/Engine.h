#pragma once
#include <vector>
#include <memory>
#include <string>

struct SDL_Window;
struct SDL_Renderer;

namespace GameEngine
{
    struct EngineConfig
    {
        int framesPerSecond = 60;
        std::string gameName = "Game";
    };

    enum class Key { Left, Right, Up, Down, Space, Escape, W, Other };

    class Sprite;
    typedef std::shared_ptr<Sprite> SpritePtr;

    class Engine
    {
    public:
        explicit Engine(const EngineConfig &config);
        Engine(const Engine &) = delete;
        Engine &operator=(const Engine &) = delete;
        ~Engine();

        void add(SpritePtr sprite);
        void remove(SpritePtr sprite);
        void run();
        void quit() { running = false; }

        bool isKeyDown(Key key) const;
        int getWidth() const;
        int getHeight() const;

        SDL_Renderer *getRenderer() const { return renderer; } // used internally by Sprite

    private:
        int framesPerSecond;
        bool running = false;
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        std::vector<SpritePtr> sprites, spritesToAdd, spritesToRemove;
    };
}
