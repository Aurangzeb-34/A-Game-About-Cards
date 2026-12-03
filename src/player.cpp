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
    if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])
        SDL_Log("Down key pressed");

    constexpr float referenceFrameRate = 60.0f;
    constexpr float frictionPerFrame = 0.0f; // 1 means no friction, 0 means full stop in one frame.
    constexpr float maxSpeed = 10000.0f;
    constexpr float gravity = 12000.0f;
    constexpr float jumpVelocity = 5000.0f;

    const bool jumpDown = keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP];
    const bool grounded = bounds_.y + bounds_.h >= static_cast<float>(windowHeight);

    if (grounded) {
        bounds_.y = windowHeight - bounds_.h;
        if (velocityY_ > 0.0f) velocityY_ = 0.0f;
    }

    const bool jumpStarted = jumpDown && grounded;
    if (jumpStarted) velocityY_ = -jumpVelocity;

    float dirX = 0.0f;
    float dirY = 0.0f;

    if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])  dirY += 1.0f;
    if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT])  dirX -= 1.0f;
    if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) dirX += 1.0f;

    // Normalize diagonal movement so it is not faster than straight movement.
    float length = std::sqrt(std::pow(dirX, 2) + std::pow(dirY, 2));
    if (length > 0.0f) {
        dirX /= length;
        dirY /= length;
    }

    const float acceleration = moveSpeed_ * referenceFrameRate;
    velocityX_ += dirX * acceleration * dt;
    if (!grounded || jumpStarted) velocityY_ += gravity * dt;
    velocityY_ += dirY * acceleration * dt;

    const float friction = std::pow(frictionPerFrame, dt * referenceFrameRate);
    velocityX_ *= friction;
    velocityY_ *= friction;

    velocityX_ = std::clamp(velocityX_, -maxSpeed, maxSpeed);
    velocityY_ = std::clamp(velocityY_, -maxSpeed, maxSpeed);

    bounds_.x += velocityX_ * dt;
    bounds_.y += velocityY_ * dt;

    if (bounds_.x < 0) {bounds_.x = 0; velocityX_ = 0;}
    if (bounds_.y < 0) {bounds_.y = 0; velocityY_ = 0;}
    if (bounds_.x + bounds_.w > windowWidth)    {bounds_.x = windowWidth - bounds_.w; velocityX_ = 0;}
    if (bounds_.y + bounds_.h > windowHeight)   {bounds_.y = windowHeight - bounds_.h; velocityY_ = 0;}
}

void Player::Render(SDL_Renderer* renderer) const {
    SDL_SetRenderDrawColor(renderer, color_.r, color_.g, color_.b, color_.a);
    SDL_RenderFillRect(renderer, &bounds_);
}