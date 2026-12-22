#pragma once
#include <memory>
#include <string>
#include "Engine.h"

struct SDL_Texture; // forward-declared, game code never needs SDL headers

namespace GameEngine
{
    struct Rect
    {
        float x, y, w, h;
    };

    // Root class for everything drawn on screen. Game classes inherit from it
    // and override tick() and the event functions they care about.
    // Always create sprites with std::make_shared and add them to the Engine.
    class Sprite : public std::enable_shared_from_this<Sprite>
    {
    public:
        virtual ~Sprite();
        Sprite(const Sprite &other) = delete;
        Sprite &operator=(const Sprite &other) = delete;

        void draw(Engine &eng) const; // Inte virtual
        const Rect &getRect() const { return rect; }
        void move(float dx, float dy)
        {
            rect.x += dx;
            rect.y += dy;
        }
        void setPosition(float x, float y)
        {
            rect.x = x;
            rect.y = y;
        }
        bool collidedWith(const SpritePtr &other) const;

        virtual void tick(Engine &eng) = 0;
        virtual void onKeyDown(Engine &eng, Key key) {}
        virtual void onMouseDown(Engine &eng, float x, float y) {}
        virtual void onCollisionWith(Engine &eng, SpritePtr other) {}

    protected:
        // imagePath should be one of the paths in Constants.h
        Sprite(Engine &eng, const std::string &imagePath, float x, float y, float scale = 1.0f);

    private:
        Rect rect;
        SDL_Texture *image = nullptr; // Alla Sprites har en image
    };
}
