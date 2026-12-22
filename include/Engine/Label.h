#pragma once
#include <cstdint>
#include <memory>
#include <string>

struct SDL_Texture;
struct TTF_Font;

namespace GameEngine
{
    class Engine;
    class Label;
    using Labelptr = std::shared_ptr<Label>;

    struct Color
    {
        uint8_t r = 255, g = 255, b = 255, a = 255;
    };

    class Label
    {
    public:
        Label(Engine &eng,
              const std::string &fontPath,
              float fontSize, const std::string &text,
              float x, float y,
              Color color = {255, 255, 255, 255},
              bool worldSpace = false);

        ~Label();

        Label(const Label &) = delete;
        Label &operator=(const Label &) = delete;

        void setText(Engine &eng, const std::string &newText);
        void setPosititon(float x, float y);
        void setColor(Engine &eng, Color newColor);

        float getWidth() const { return w; }
        float getHeight() const { return h; }

        void draw(const Engine &eng) const;

    private:
            void rebuildTexture(Engine &eng);

            TTF_Font *font = nullptr;
            SDL_Texture *texture = nullptr;
            std::string text;
            Color color;
            float x = 0, y = 0, w = 0, h = 0;
            bool worldSpace = false;

    };

}