#include "player.h"

#include <algorithm>
#include <cmath>
#include <iostream>

Player::Player(int windowWidth, int windowHeight)
    : bounds_{
          (windowWidth - 48.0f) * 0.5f,
          (windowHeight - 48.0f) * 0.5f,
          48.0f,
          48.0f
      } {}

void Player::Update(const bool* keys, float dt, int windowWidth, int windowHeight) {
    static int tick = 0;
    tick += 1;
    static int count = 30;
    //if (tick % count == 0) std::cout << dirY << std::endl;

    // Define variables for movement.
    static const float friction = 1.1f;
    static const float maxSpeed = 10000.0f;
    static const float gravity = 5.0f;
    static const float jumpHeight = 50.0f;

    static float velX = 0.0f;
    static float velY = 0.0f;
    // Appy grravity.
    velY += gravity;

    float dirX = 0.0f;
    float dirY = 0.0f;

    // Read the current keyboard state and support both key layouts.
    if ((keys[SDL_SCANCODE_W] || keys[SDL_SCANCODE_UP]) && bounds_.y  + bounds_.h == windowHeight)    {dirY -= 1.0f; velY = 0.0f;}
    if (keys[SDL_SCANCODE_S] || keys[SDL_SCANCODE_DOWN])  dirY += 1.0f;
    if (keys[SDL_SCANCODE_A] || keys[SDL_SCANCODE_LEFT])  dirX -= 1.0f;
    if (keys[SDL_SCANCODE_D] || keys[SDL_SCANCODE_RIGHT]) dirX += 1.0f;

    // Normalize diagonal movement so it is not faster than straight movement.
    float length = std::sqrt(std::pow(dirX, 2) + std::pow(dirY, 2));
    if (length > 0.0f) {
        dirX /= length;
        dirY /= length;
    }
    if (dirY < 0) dirY = -jumpHeight;

    // Add the normalized direction to the player velocity.
    velX += dirX;
    velY += dirY;

    // Apply friction to slow the player.
    velX /= friction;
    velY /= friction;

    // Appy speed cap.
    velX = std::clamp(velX, -maxSpeed, maxSpeed);
    velY = std::clamp(velY, -maxSpeed, maxSpeed);

    // Move the player using frame-independent time.
    bounds_.x += velX * moveSpeed_ * dt;
    bounds_.y += velY * moveSpeed_ * dt;

    // Keep the player inside the visible window and reset their velocity if the hit the edge.
    if (bounds_.x < 0) {bounds_.x = 0; velX = 0;}
    if (bounds_.y < 0) {bounds_.y = 0; velY = 0;}
    if (bounds_.x + bounds_.w > windowWidth)    {bounds_.x = windowWidth - bounds_.w; velX = 0;}
    if (bounds_.y + bounds_.h > windowHeight)   {bounds_.y = windowHeight - bounds_.h; velY = 0;}


    //bounds_.x = std::clamp(bounds_.x, 0.0f, static_cast<float>(windowWidth) - bounds_.w);
    //bounds_.y = std::clamp(bounds_.y, 0.0f, static_cast<float>(windowHeight) - bounds_.h);
}

void Player::Render(SDL_Renderer* renderer) const {
    SDL_SetRenderDrawColor(renderer, color_.r, color_.g, color_.b, color_.a);
    SDL_RenderFillRect(renderer, &bounds_);
}