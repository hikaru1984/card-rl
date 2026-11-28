#include "SDL_scancode.h"
#include <SDL.h>
#include <cstdlib>

namespace jul {

void handleEvent(const SDL_Event& event, bool& running)
{
    switch (event.type) {
    case SDL_QUIT:
        running = false;
        break;
    case SDL_KEYDOWN:
        if (event.key.keysym.sym == SDLK_ESCAPE ) {
            running = false;
        }
        if (event.key.keysym.scancode == SDL_SCANCODE_Q ) {
            running = false;
        }
        break;
    default:
        break;
    }
}

void update(double dt)
{
    (void) dt;
}

void render(SDL_Renderer* renderer)
{
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_RenderPresent(renderer);
}

}

int main(int argc, char** argv)
{
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Window* window = SDL_CreateWindow(
        "Card RL",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        1280, 720,
        SDL_WINDOW_SHOWN);
    if (window == nullptr) {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Renderer* renderer =
        SDL_CreateRenderer(window, -1, SDL_RENDERER_PRESENTVSYNC);
    if (renderer == nullptr) {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    double freq = static_cast<double>(SDL_GetPerformanceFrequency());
    Uint64 t0 = SDL_GetPerformanceCounter();
    bool running = true;

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            jul::handleEvent(event, running);
        }

        Uint64 t1 = SDL_GetPerformanceCounter();
        double dt = static_cast<double>(t1 - t0) / freq;
        t0 = t1;

        jul::update(dt);
        jul::render(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return EXIT_SUCCESS;
}
