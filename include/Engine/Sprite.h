#pragma once
#include <memory>
#include <string>
#include "Engine.h"

struct SDL_Texture;

namespace GameEngine
{
    struct Hitbox
    {
        float x, y, width, height;
    };

    enum class Direction { RIGHT, LEFT, UP, DOWN };
    class Sprite : public std::enable_shared_from_this<Sprite>
    {
    public:
        virtual ~Sprite();
        Sprite(const Sprite &other) = delete;
        Sprite &operator=(const Sprite &other) = delete;

        void draw(Engine &engine) const;
        const Hitbox &getHitbox() const { return hitbox; }
        void move(float dx, float dy)
        {
            hitbox.x += dx;
            hitbox.y += dy;
        }
        void setPosition(float x, float y)
        {
            hitbox.x = x;
            hitbox.y = y;
        }
        bool collidedWith(const SpritePtr &other) const;

        virtual void tick(Engine &engine) = 0;
        virtual void onKeyDown(Engine &engine, Key key) {}
        virtual void onMouseDown(Engine &engine, float x, float y) {}
        virtual void onCollisionWith(Engine &engine, SpritePtr other) {}

        void setDirection(Direction direction);
        Direction getDirection() const { return facing; }

        bool isOffScreen(const Engine &engine) const;

    protected:
        Sprite(Engine &engine, const std::string &imagePath, float x, float y, float scale = 1.0f);

    private:
        Hitbox hitbox;
        SDL_Texture *image = nullptr;
        Direction facing = Direction::UP;
        double angle = 0;

    };
}
