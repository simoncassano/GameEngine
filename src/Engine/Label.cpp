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

    void Label::setColor(Engine &eng, Color, newColor)
    {
        color = newColor;
        rebuildTexture(eng);
    }

}