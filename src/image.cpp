#include "image.h"

#include <SDL3_image/SDL_image.h>

Image::Image(SDL_Renderer* renderer, const std::string& filePath) {
    texture = IMG_LoadTexture(renderer, filePath.c_str());
    if (!texture) {
        SDL_Log("Failed to load image '%s': %s", filePath.c_str(), SDL_GetError());
        return;
    }

    SDL_GetTextureSize(texture, &width, &height);
}

Image::~Image() {
    if (texture) {
        SDL_DestroyTexture(texture);
    }
}

bool Image::IsLoaded() const {
    return texture != nullptr;
}

float Image::Width() const {
    return width;
}

float Image::Height() const {
    return height;
}

void Image::Render(SDL_Renderer* renderer, float x, float y) const {
    Render(renderer, x, y, width, height);
}

void Image::Render(SDL_Renderer* renderer, float x, float y, float width, float height) const {
    if (!texture) {
        return;
    }

    SDL_FRect destination{
        x,
        y,
        width,
        height
    };
    SDL_RenderTexture(renderer, texture, nullptr, &destination);
}
