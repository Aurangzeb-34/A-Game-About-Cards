#include "player.h"

#include <algorithm>
#include <cmath>

Player::Player(int windowWidth, int windowHeight)
    : bounds_{
          (windowWidth - 48.0f) * 0.5f,
          (windowHeight - 48.0f) * 0.5f,
          48.0f,
          48.0f
      } {}

void Player::Update(const bool* keys, float dt, int windowWidth, int windowHeight) {
    // Read the current keyboard state and support both key layouts.
    float dirX = 0.0f;
    float dirY = 0.0f;

    if (keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP])    dirY -= 1.0f;
    if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])  dirY += 1.0f;
    if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT])  dirX -= 1.0f;
    if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) dirX += 1.0f;

    // Normalize diagonal movement so it is not faster than straight movement.
    float length = std::sqrt(dirX * dirX + dirY * dirY);
    if (length > 0.0f) {
        dirX /= length;
        dirY /= length;
    }

    // Move the player using frame-independent time.
    bounds_.x += dirX * moveSpeed_ * dt;
    bounds_.y += dirY * moveSpeed_ * dt;

    // Keep the player inside the visible window.
    bounds_.x = std::clamp(bounds_.x, 0.0f, static_cast<float>(windowWidth) - bounds_.w);
    bounds_.y = std::clamp(bounds_.y, 0.0f, static_cast<float>(windowHeight) - bounds_.h);
}

void Player::Render(SDL_Renderer* renderer) const {
    SDL_SetRenderDrawColor(renderer, color_.r, color_.g, color_.b, color_.a);
    SDL_RenderFillRect(renderer, &bounds_);
}
