#include "player.h"

#include <utility>

Player::Player() = default;

void Player::Update(const bool* keys, float dt, int windowWidth, int windowHeight) {}

void Player::Render(SDL_Renderer* renderer) const {
    for (const auto& placedImage : images) {
        placedImage->image->Render(
            renderer,
            placedImage->x,
            placedImage->y,
            placedImage->width,
            placedImage->height
        );
    }
}

int Player::AddImage(SDL_Renderer* renderer, const std::string& filePath,
                     float x, float y, float width, float height) {
    auto placedImage = std::make_unique<PlacedImage>();
    placedImage->image = std::make_unique<Image>(renderer, filePath);
    placedImage->x = x;
    placedImage->y = y;
    placedImage->width = width;
    placedImage->height = height;

    if (!placedImage->image->IsLoaded()) {
        return -1;
    }

    const int imageId = static_cast<int>(images.size());
    images.push_back(std::move(placedImage));
    return imageId;
}

int Player::AddImage(SDL_Renderer* renderer, const std::string& filePath,
                     float x, float y) {
    auto placedImage = std::make_unique<PlacedImage>();
    placedImage->image = std::make_unique<Image>(renderer, filePath);
    placedImage->x = x;
    placedImage->y = y;
    placedImage->width = placedImage->image->Width();
    placedImage->height = placedImage->image->Height();

    if (!placedImage->image->IsLoaded()) {
        return -1;
    }

    const int imageId = static_cast<int>(images.size());
    images.push_back(std::move(placedImage));
    return imageId;
}

void Player::SetImagePosition(int imageId, float x, float y) {
    if (imageId >= 0 && imageId < static_cast<int>(images.size())) {
        images[imageId]->x = x;
        images[imageId]->y = y;
    }
}

void Player::SetImageSize(int imageId, float width, float height) {
    if (imageId >= 0 && imageId < static_cast<int>(images.size())) {
        images[imageId]->width = width;
        images[imageId]->height = height;
    }
}

void Player::RemoveImage(int imageId) {
    if (imageId >= 0 && imageId < static_cast<int>(images.size())) {
        images.erase(images.begin() + imageId);
    }
}

void Player::ClearImages() {
    images.clear();
}