#include "Engine/Sprite.h"
#include "Engine/Engine.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <cstdlib>
#include <iostream>

namespace GameEngine
{
    Sprite::Sprite(Engine &engine, const std::string &imagePath, float x, float y, float scale)
    {
        image = IMG_LoadTexture(engine.getRenderer(), imagePath.c_str());
        if (!image)
        {
            std::cerr << "No such file: " << imagePath << std::endl;
            std::exit(EXIT_FAILURE);
        }
        SDL_SetTextureScaleMode(image, SDL_SCALEMODE_NEAREST); // keep pixel art sharp
        hitbox = {x, y, image->w * scale, image->h * scale};
    }

    Sprite::~Sprite()
    {
        SDL_DestroyTexture(image);
    }

    void Sprite::draw(Engine &engine) const
    {
        const Engine::Camera &camera = engine.getCamera();
        SDL_FRect destination{hitbox.x - camera.getX(), hitbox.y - camera.getY(), hitbox.width, hitbox.height};
        SDL_RenderTextureRotated(engine.getRenderer(), image, nullptr, &destination, angle, nullptr, SDL_FLIP_NONE);
    }
    bool Sprite::collidedWith(const SpritePtr &other) const
    {
        SDL_FRect ownRect{hitbox.x, hitbox.y, hitbox.width, hitbox.height};
        SDL_FRect otherRect{other->hitbox.x, other->hitbox.y, other->hitbox.width, other->hitbox.height};
        return SDL_HasRectIntersectionFloat(&ownRect, &otherRect);
    }

    void Sprite::setDirection(Direction direction)
    {
        facing = direction;
        switch (direction)
        {
            case Direction::UP:    angle = 0;   break;
            case Direction::RIGHT: angle = 90;  break;
            case Direction::DOWN:  angle = 180; break;
            case Direction::LEFT:  angle = 270; break;
        }
    }

    bool Sprite::isOffScreen(const Engine &engine) const
    {
        bool outsideX = hitbox.x + hitbox.width < 0 || hitbox.x > engine.getWidth();
        bool outsideY = hitbox.y + hitbox.height < 0 || hitbox.y > engine.getHeight();
        return outsideX || outsideY;
    }
}
