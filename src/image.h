#pragma once

#include <SDL3/SDL.h>

#include <string>

class Image {
public:
    Image(SDL_Renderer* renderer, const std::string& filePath);
    ~Image();

    Image(const Image&) = delete;
    Image& operator=(const Image&) = delete;

    bool IsLoaded() const;
    float Width() const;
    float Height() const;
    void Render(SDL_Renderer* renderer, float x, float y) const;
    void Render(SDL_Renderer* renderer, float x, float y, float width, float height) const;

private:
    SDL_Texture* texture = nullptr;
    float width = 0.0f;
    float height = 0.0f;
};
