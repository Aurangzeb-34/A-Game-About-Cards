#pragma once

#include <SDL3/SDL.h>

class Player {
public:
    Player(int windowWidth, int windowHeight);

    void Update(const bool* keys, float dt, int windowWidth, int windowHeight);
    void Render(SDL_Renderer* renderer) const;

private:
    int x, y;
    int width, height;
};
