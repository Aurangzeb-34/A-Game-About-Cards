#include "game.h"

#include <SDL3/SDL.h>

#include "player.h"
#include "double_pendulum.h"

int RunGame() {
    // Initialize SDL subsystems needed by the window and game.
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow(
        "My Game",
        GameConfig::WindowWidth,
        GameConfig::WindowHeight,
        SDL_WINDOW_RESIZABLE
    );
    if (!window) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    // Synchronize rendering with the display refresh rate.
    SDL_SetRenderVSync(renderer, 1);

    Player player(GameConfig::WindowWidth, GameConfig::WindowHeight);
    DoublePendulum pendulum;

    // Track elapsed time so movement remains consistent across frame rates.
    Uint64 lastTicks = SDL_GetTicksNS();
    bool running = true;
    bool isFullscreen = false;
    SDL_Event event;

    while (running) {
        // Convert nanoseconds into seconds and cap unusually large delays.
        Uint64 currentTicks = SDL_GetTicksNS();
        float dt = static_cast<float>(currentTicks - lastTicks) / 1'000'000'000.0f;
        lastTicks = currentTicks;
        if (dt > 0.05f) dt = 0.05f;

        // Handle window, keyboard, and application events.
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
            if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
                if (event.key.key == SDLK_ESCAPE) {
                    running = false;
                }
                if (event.key.key == SDLK_F11) {
                    isFullscreen = !isFullscreen;
                    SDL_SetWindowFullscreen(window, isFullscreen);
                }
            }
        }

        int curW = GameConfig::WindowWidth;
        int curH = GameConfig::WindowHeight;
        SDL_GetWindowSize(window, &curW, &curH);

        player.Update(SDL_GetKeyboardState(nullptr), dt, curW, curH);
        pendulum.Update(SDL_GetKeyboardState(nullptr), dt, curW, curH);

        // Draw the background, player, and completed frame.
        SDL_SetRenderDrawColor(
            renderer,
            GameConfig::BackgroundColor.red,
            GameConfig::BackgroundColor.green,
            GameConfig::BackgroundColor.blue,
            GameConfig::BackgroundColor.alpha
        );
        SDL_RenderClear(renderer);
        player.Render(renderer);
        pendulum.Render(renderer, curW, curH);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
