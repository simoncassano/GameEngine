#include "Engine.h"
#include "Sprite.h"
#include "Constants.h"
#include <iostream>

using namespace constants;

namespace GameEngine
{

    Engine::Engine(const EngineConfig& config)
        : framesPerSecond(config.framesPerSecond), win(nullptr), ren(nullptr)
    {
        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
            exit(EXIT_FAILURE);
        }

        win = SDL_CreateWindow(config.gameName.c_str(), cnts::gScreenWidth, cnts::gScreenHeight, 0);
        if (!win)
        {
            std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
            exit(EXIT_FAILURE);
        }

        ren = SDL_CreateRenderer(win, NULL);
        if (!ren)
        {
            std::cerr << "SDL_CreateRenderer failed: " << SDL_GetError() << std::endl;
            exit(EXIT_FAILURE);
        }

        srand(time(NULL));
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

    void Engine::run()
    {
        const int TICKINTERVAL = 1000 / framesPerSecond; // In miliseconds

        bool running = true;
        while (running)
        {
            Uint64 nextTick = SDL_GetTicks() + TICKINTERVAL;
            SDL_Event event;
            while (SDL_PollEvent(&event))
            {
                switch (event.type)
                {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    for (SpritePtr spr : sprites)
                        spr->onMouseDown(event);
                    break;
                    // Fler händelser utelämnade för minska kodmängden i exemplet
                } // switch
            } // while event

            for (SpritePtr spr : sprites)
                spr->tick();

            for (SpritePtr spr : added)
                sprites.push_back(spr);
            added.clear();

            for (SpritePtr spr : removed)
            {
                for (int pos = 0; pos < sprites.size(); pos++)
                {
                    auto iter = sprites.begin() + pos;
                    if (spr == *iter)
                    {
                        sprites.erase(iter);
                        break;
                    } // if
                } // for pos
            } // for spr
            removed.clear();

            for (size_t i = 0; i < sprites.size(); i++)
                for (size_t j = i + 1; j < sprites.size(); j++)
                    if (sprites[i]->collidedWith(sprites[j])) {
                        sprites[i]->onCollisionWith(sprites[j]);
                        sprites[j]->onCollisionWith(sprites[i]);
        }
            SDL_SetRenderDrawColor(ren, 255, 255, 255, 255);
            SDL_RenderClear(ren);
            for (SpritePtr spr : sprites)
                spr->draw();
            SDL_RenderPresent(ren);

            Sint64 delay = nextTick - SDL_GetTicks();
            if (delay > 0){
                SDL_Delay(delay);
            }
                
        } // while running
    } // run

} // namspace gui