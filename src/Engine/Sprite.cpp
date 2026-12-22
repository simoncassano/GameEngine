#include "Engine/Sprite.h"
#include "Engine/Engine.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <cstdlib>
#include <iostream>

namespace GameEngine
{
    Sprite::Sprite(Engine &eng, const std::string &imagePath, float x, float y, float scale)
    {
        image = IMG_LoadTexture(eng.getRen(), imagePath.c_str());
        if (!image)
        {
            std::cerr << "No such file: " << imagePath << std::endl;
            std::exit(EXIT_FAILURE);
        }
        SDL_SetTextureScaleMode(image, SDL_SCALEMODE_NEAREST); // keep pixel art sharp
        rect = {x, y, image->w * scale, image->h * scale};
    }

    Sprite::~Sprite()
    {
        SDL_DestroyTexture(image);
    }

    void Sprite::draw(Engine &eng) const
    {
        SDL_FRect r{rect.x, rect.y, rect.w, rect.h};
        SDL_RenderTexture(eng.getRen(), image, nullptr, &r);
    }

    bool Sprite::collidedWith(const SpritePtr &other) const
    {
        SDL_FRect a{rect.x, rect.y, rect.w, rect.h};
        SDL_FRect b{other->rect.x, other->rect.y, other->rect.w, other->rect.h};
        return SDL_HasRectIntersectionFloat(&a, &b);
    }
}
