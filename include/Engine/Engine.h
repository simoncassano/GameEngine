#pragma once
#include <vector>
#include <memory>
#include <string>

struct SDL_Window;
struct SDL_Renderer;
struct SDL_Texture;

namespace GameEngine
{
    struct EngineConfig
    {
        int framesPerSecond = 60;
        std::string gameName = "Game";
        int screenWidth = 640, screenHeight = 480;
        int mapWidth = 1280, mapHeight = 960;

    };

    enum class Key { Left, Right, Up, Down, Space, Escape, W, Other };

    class Sprite;
    typedef std::shared_ptr<Sprite> SpritePtr;

    class Engine
    {
    public:
        // Decides which part of the map is shown on screen
        class Camera
        {
        public:
            void follow(SpritePtr sprite) { target = sprite; }
            void centerOnMap() { target.reset(); }
            float getX() const { return x; }
            float getY() const { return y; }

        private:
            friend class Engine; // only the engine calls update()
            void update();

            std::weak_ptr<Sprite> target; // empty = center of the map
            float x = 0, y = 0;           // top left corner of the view, in map coordinates
        };

        explicit Engine(const EngineConfig &config);
        Engine(const Engine &) = delete;
        Engine &operator=(const Engine &) = delete;
        ~Engine();

        void add(SpritePtr sprite);
        void remove(SpritePtr sprite);
        void setBackground(const std::string &imagePath); // tiled over the whole map
        void run();
        void quit() { running = false; }

        bool isKeyDown(Key key) const;
        int getWidth() const;  // map size, not window size
        int getHeight() const;
        Camera &getCamera() { return camera; }
        const Camera &getCamera() const { return camera; }

        SDL_Renderer *getRenderer() const { return renderer; } // used internally by Sprite

    private:
        Camera camera;
        int framesPerSecond;
        bool running = false;
        SDL_Window *window = nullptr;
        SDL_Renderer *renderer = nullptr;
        SDL_Texture *background = nullptr;
        std::vector<SpritePtr> sprites, spritesToAdd, spritesToRemove;
    };
}
