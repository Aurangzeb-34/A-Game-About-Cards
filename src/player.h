#pragma once

#include <SDL3/SDL.h>

#include "image.h"

#include <memory>
#include <string>
#include <vector>

class Player {
public:
    Player();

    void Update(const bool* keys, float dt, int windowWidth, int windowHeight);
    void Render(SDL_Renderer* renderer) const;

    int AddImage(SDL_Renderer* renderer, const std::string& filePath,
                 float x, float y, float width, float height);
    int AddImage(SDL_Renderer* renderer, const std::string& filePath,
                 float x, float y);
    void SetImagePosition(int imageId, float x, float y);
    void SetImageSize(int imageId, float width, float height);
    void RemoveImage(int imageId);
    void ClearImages();

private:
    struct PlacedImage {
        std::unique_ptr<Image> image;
        float x = 0.0f;
        float y = 0.0f;
        float width = 0.0f;
        float height = 0.0f;
    };

    std::vector<std::unique_ptr<PlacedImage>> images;
};
