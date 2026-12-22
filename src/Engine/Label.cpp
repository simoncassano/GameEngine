#include "Engine/Label.h"
#include "Engine/Engine.h"
#include <SDL3_ttf/SDL_ttf.h>
#include <cstdlib>
#include <iostream>
#include <SDL3/SDL.h>

namespace GameEngine
{
    Label::Label(Engine &eng, const std::string &fontPath, float fontSize,
                 const std::string &text, float x, float y, Color color, bool worldSpace)
        : text(text), color(color), x(x), y(y), worldSpace(worldSpace)
    {
        font = TTF_OpenFont(fontPath.c_str(), fontSize);
        if (!font)
        {
            std::cerr << "Failed to load font: " << fontPath
                      << " (" << SDL_GetError() << ")" << std::endl;
            std::exit(EXIT_FAILURE);
        }
        rebuildTexture(eng);
    }

    Label::~Label()
    {
        if (texture)
            SDL_DestroyTexture(texture);
        if (font)
            TTF_CloseFont(font);
    }

    void Label::setText(Engine &eng, const std::string &newText)
    {
        if (newText == text)
            return;
        text = newText;
        rebuildTexture(eng);
    }

    void Label::setColor(Engine &eng, Color newColor)
    {
        color = newColor;
        rebuildTexture(eng);
    }

    void Label::setPosition(float newX, float newY)
    {
        x = newX;
        y = newY;
    }

    void Label::rebuildTexture(Engine &eng)
    {
        if (texture)
        {
            SDL_DestroyTexture(texture);
            texture = nullptr;
        }
        if (text.empty())
        {
            w = h = 0;
            return;
        }

        SDL_Color sdlColor{color.r, color.g, color.b, color.a};
        SDL_Surface *surf = TTF_RenderText_Blended(font, text.c_str(), text.size(), sdlColor);
        if (!surf)
            return;

        texture = SDL_CreateTextureFromSurface(eng.getRenderer(), surf);
        w = static_cast<float>(surf->w);
        h = static_cast<float>(surf->h);
        SDL_DestroySurface(surf);
    }

    void Label::draw(const Engine &eng) const
    {
        if (!texture)
            return;
        float drawX = worldSpace ? x - eng.getCamera().getX() : x;
        float drawY = worldSpace ? y - eng.getCamera().getY() : y;
        SDL_FRect dst{drawX, drawY, w, h};
        SDL_RenderTexture(eng.getRenderer(), texture, nullptr, &dst);
    }

}