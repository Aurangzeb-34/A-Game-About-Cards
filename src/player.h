#pragma once

#include <SDL3/SDL.h>

class Player {
public:
    Player(int windowWidth, int windowHeight);

    void Update(const bool* keys, float dt, int windowWidth, int windowHeight);
    void Render(SDL_Renderer* renderer) const;

private:
    SDL_FRect bounds_;
    inline static constexpr float playerSize_ = 480.0f;
    const float moveSpeed_ = 200.0f;
    float velocityX_ = 0.0f;
    float velocityY_ = 0.0f;
    inline static constexpr SDL_Color color_{80, 210, 255, 255};
};
