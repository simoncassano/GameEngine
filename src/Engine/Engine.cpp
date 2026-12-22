#include "Engine/Engine.h"
#include "Engine/Sprite.h"
#include "Engine/Constants.h"
#include <SDL3/SDL.h>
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

        win = SDL_CreateWindow(config.gameName.c_str(), constants::gScreenWidth, constants::gScreenHeight, 0);
        if (!win)
        {
            std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
            std::exit(EXIT_FAILURE);
        }

        ren = SDL_CreateRenderer(win, nullptr);
        if (!ren)
        {
            std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << std::endl;
            std::exit(EXIT_FAILURE);
        }

        std::srand(static_cast<unsigned>(std::time(nullptr)));
    }

    Engine::~Engine()
    {
        // Sprites own textures, so release them before the renderer
        added.clear();
        removed.clear();
        sprites.clear();

        SDL_DestroyRenderer(ren);
        SDL_DestroyWindow(win);
        SDL_Quit();
    }

    void Engine::add(SpritePtr spr)
    {
        added.push_back(spr);
    }

    void Engine::remove(SpritePtr spr)
    {
        removed.push_back(spr);
    }

    bool Engine::isKeyDown(Key key) const
    {
        SDL_Scancode sc = toScancode(key);
        return sc != SDL_SCANCODE_UNKNOWN && SDL_GetKeyboardState(nullptr)[sc];
    }

    int Engine::getWidth() const { return constants::gScreenWidth; }
    int Engine::getHeight() const { return constants::gScreenHeight; }

    void Engine::run()
    {
        const Uint64 TICKINTERVAL = 1000 / framesPerSecond; // In milliseconds

        running = true;
        while (running)
        {
            Uint64 nextTick = SDL_GetTicks() + TICKINTERVAL;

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
                        for (SpritePtr spr : sprites)
                            spr->onKeyDown(*this, toKey(event.key.key));
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    for (SpritePtr spr : sprites)
                        spr->onMouseDown(*this, event.button.x, event.button.y);
                    break;
                }
            }

            // 2. Update
            for (SpritePtr spr : sprites)
                spr->tick(*this);

            // 3. Collisions
            for (size_t i = 0; i < sprites.size(); i++)
                for (size_t j = i + 1; j < sprites.size(); j++)
                    if (sprites[i]->collidedWith(sprites[j]))
                    {
                        sprites[i]->onCollisionWith(*this, sprites[j]);
                        sprites[j]->onCollisionWith(*this, sprites[i]);
                    }

            // 4. Apply adds/removes (deferred so the lists aren't changed while iterating)
            for (SpritePtr spr : added)
                sprites.push_back(spr);
            added.clear();

            for (SpritePtr spr : removed)
                std::erase(sprites, spr);
            removed.clear();

            // 5. Draw
            SDL_SetRenderDrawColor(ren, 0, 0, 0, 255);
            SDL_RenderClear(ren);
            for (SpritePtr spr : sprites)
                spr->draw(*this);
            SDL_RenderPresent(ren);

            // 6. Wait to keep the frame rate
            Sint64 delay = static_cast<Sint64>(nextTick) - static_cast<Sint64>(SDL_GetTicks());
            if (delay > 0)
                SDL_Delay(static_cast<Uint32>(delay));
        }
    }

} // namespace GameEngine
