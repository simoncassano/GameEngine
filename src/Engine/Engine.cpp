#include "Engine/Engine.h"
#include "Engine/Sprite.h"
#include "Engine/Constants.h"
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <iostream>

namespace GameEngine
{
    namespace
    {
        // Translates SDL keys to the engine's own Key enum
        Key toKey(SDL_Keycode code)
        {
            switch (code)
            {
            case SDLK_LEFT:   return Key::Left;
            case SDLK_RIGHT:  return Key::Right;
            case SDLK_UP:     return Key::Up;
            case SDLK_DOWN:   return Key::Down;
            case SDLK_SPACE:  return Key::Space;
            case SDLK_ESCAPE: return Key::Escape;
            case SDLK_W:      return Key::W;
            default:          return Key::Other;
            }
        }

        SDL_Scancode toScancode(Key key)
        {
            switch (key)
            {
            case Key::Left:   return SDL_SCANCODE_LEFT;
            case Key::Right:  return SDL_SCANCODE_RIGHT;
            case Key::Up:     return SDL_SCANCODE_UP;
            case Key::Down:   return SDL_SCANCODE_DOWN;
            case Key::Space:  return SDL_SCANCODE_SPACE;
            case Key::Escape: return SDL_SCANCODE_ESCAPE;
            case Key::W:      return SDL_SCANCODE_W;
            default:          return SDL_SCANCODE_UNKNOWN;
            }
        }
    }

    Engine::Engine(const EngineConfig &config)
        : framesPerSecond(config.framesPerSecond)
    {
        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
            std::exit(EXIT_FAILURE);
        }

        window = SDL_CreateWindow(config.gameName.c_str(), constants::gScreenWidth, constants::gScreenHeight, 0);
        if (!window)
        {
            std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
            std::exit(EXIT_FAILURE);
        }

        renderer = SDL_CreateRenderer(window, nullptr);
        if (!renderer)
        {
            std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << std::endl;
            std::exit(EXIT_FAILURE);
        }

        std::srand(static_cast<unsigned>(std::time(nullptr)));
    }

    Engine::~Engine()
    {
        // Sprites own textures, so release them before the renderer
        spritesToAdd.clear();
        spritesToRemove.clear();
        sprites.clear();

        SDL_DestroyTexture(background);
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
    }

    void Engine::add(SpritePtr sprite)
    {
        spritesToAdd.push_back(sprite);
    }

    void Engine::remove(SpritePtr sprite)
    {
        spritesToRemove.push_back(sprite);
    }

    void Engine::setBackground(const std::string &imagePath)
    {
        SDL_Texture *newBackground = IMG_LoadTexture(renderer, imagePath.c_str());
        if (!newBackground)
        {
            std::cerr << "Could not load background " << imagePath << ": " << SDL_GetError() << std::endl;
            std::exit(EXIT_FAILURE);
        }
        SDL_DestroyTexture(background);
        background = newBackground;
    }

    bool Engine::isKeyDown(Key key) const
    {
        SDL_Scancode scancode = toScancode(key);
        return scancode != SDL_SCANCODE_UNKNOWN && SDL_GetKeyboardState(nullptr)[scancode];
    }

    int Engine::getWidth() const { return constants::gMapWidth; }
    int Engine::getHeight() const { return constants::gMapHeight; }

    void Engine::Camera::update()
    {
        using namespace constants;
        float centerX = gMapWidth / 2.0f;
        float centerY = gMapHeight / 2.0f;

        if (SpritePtr sprite = target.lock())
        {
            const Hitbox &hitbox = sprite->getHitbox();
            centerX = hitbox.x + hitbox.width / 2;
            centerY = hitbox.y + hitbox.height / 2;
        }

        // Never show anything outside the map
        x = std::clamp(centerX - gScreenWidth / 2.0f, 0.0f, static_cast<float>(gMapWidth - gScreenWidth));
        y = std::clamp(centerY - gScreenHeight / 2.0f, 0.0f, static_cast<float>(gMapHeight - gScreenHeight));
    }

    void Engine::run()
    {
        const Uint64 frameDuration = 1000 / framesPerSecond; // In milliseconds

        running = true;
        while (running)
        {
            Uint64 nextFrameTime = SDL_GetTicks() + frameDuration;

            // 1. Events
            SDL_Event event;
            while (SDL_PollEvent(&event))
            {
                switch (event.type)
                {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;
                case SDL_EVENT_KEY_DOWN:
                    if (!event.key.repeat)
                    {
                        for (SpritePtr sprite : sprites)
                        {
                            sprite->onKeyDown(*this, toKey(event.key.key));
                        }
                    }
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    for (SpritePtr sprite : sprites)
                    {
                        sprite->onMouseDown(*this, event.button.x, event.button.y);
                    }
                    break;
                }
            }

            // 2. Update
            for (SpritePtr sprite : sprites)
            {
                sprite->tick(*this);
            }

            // 3. Collisions
            for (size_t i = 0; i < sprites.size(); i++)
            {
                for (size_t j = i + 1; j < sprites.size(); j++)
                {
                    if (sprites[i]->collidedWith(sprites[j]))
                    {
                        sprites[i]->onCollisionWith(*this, sprites[j]);
                        sprites[j]->onCollisionWith(*this, sprites[i]);
                    }
                }
            }

            // 4. Apply adds/removes (deferred so the lists aren't changed while iterating)
            for (SpritePtr sprite : spritesToAdd)
            {
                sprites.push_back(sprite);
            }
            spritesToAdd.clear();

            for (SpritePtr sprite : spritesToRemove)
            {
                std::erase(sprites, sprite);
            }
            spritesToRemove.clear();

            // 5. Draw
            camera.update();
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            if (background)
            {
                SDL_FRect mapArea{-camera.getX(), -camera.getY(),
                                  static_cast<float>(getWidth()), static_cast<float>(getHeight())};
                SDL_RenderTextureTiled(renderer, background, nullptr, 1.0f, &mapArea);
            }
            for (SpritePtr sprite : sprites)
            {
                sprite->draw(*this);
            }
            SDL_RenderPresent(renderer);

            // 6. Wait to keep the frame rate
            Sint64 delay = static_cast<Sint64>(nextFrameTime) - static_cast<Sint64>(SDL_GetTicks());
            if (delay > 0)
            {
                SDL_Delay(static_cast<Uint32>(delay));
            }
        }
    }

} // namespace GameEngine
