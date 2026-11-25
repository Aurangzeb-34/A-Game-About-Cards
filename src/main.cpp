#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <algorithm>
#include <cmath>

int main(int argc, char* argv[]) {
    // Initialize SDL subsystems needed by the window and game.
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_GAMEPAD)) {
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return 1;
    }

    // Start with a 16:9 window size; SDL may resize it later.
    const int WINDOW_W = 1280;
    const int WINDOW_H = 720;

    SDL_Window* window = SDL_CreateWindow("My Custom C++ Game", WINDOW_W, WINDOW_H, SDL_WINDOW_RESIZABLE);
    if (!window) {
        SDL_Log("Window creation failed: %s", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);
    // Synchronize rendering with the display refresh rate.
    SDL_SetRenderVSync(renderer, 1);

    // Center the player in the window and give it a fixed size.
    SDL_FRect player = {
        (WINDOW_W - 48.0f) * 0.5f,
        (WINDOW_H - 48.0f) * 0.5f,
        48.0f,
        48.0f
    };
    const float moveSpeed = 1000.0f;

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

        // Read the current keyboard state for movement and support both key layouts.
        const bool* keys = SDL_GetKeyboardState(nullptr);
        float dirX = 0.0f;
        float dirY = 0.0f;

        if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP])    dirY -= 1.0f;
        if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])  dirY += 1.0f;
        if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT])  dirX -= 1.0f;
        if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) dirX += 1.0f;

        // Normalize diagonal movement so it is not faster than horizontal or vertical movement.
        float length = std::sqrt(dirX * dirX + dirY * dirY);
        if (length > 0.0f) {
            dirX /= length;
            dirY /= length;
        }

        // Use the live window size because the window can be resized or fullscreened.
        int curW = WINDOW_W;
        int curH = WINDOW_H;
        SDL_GetWindowSize(window, &curW, &curH);

        // Move the player using frame-independent time.
        player.x += dirX * moveSpeed * dt;
        player.y += dirY * moveSpeed * dt;

        // Keep the player inside the visible window.
        player.x = std::clamp(player.x, 0.0f, static_cast<float>(curW) - player.w);
        player.y = std::clamp(player.y, 0.0f, static_cast<float>(curH) - player.h);

        // Draw a dark background, the player, and present the completed frame.
        SDL_SetRenderDrawColor(renderer, 25, 25, 35, 100);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 80, 210, 255, 255);
        SDL_RenderFillRect(renderer, &player);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
