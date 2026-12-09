#include "player.h"

#include <algorithm>
#include <cmath>
#include <iostream>

Player::Player(int windowWidth, int windowHeight) {}

void Player::Update(const bool* keys, float dt, int windowWidth, int windowHeight) {
    std::cout << keys[SDL_SCANCODE_UP] << std::endl;
}

void Player::Render(SDL_Renderer* renderer) const {
    SDL_SetRenderDrawColor(renderer, color_.r, color_.g, color_.b, color_.a);
    SDL_RenderFillRect(renderer, &bounds_);
}