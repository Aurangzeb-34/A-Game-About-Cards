#pragma once

#include <cstdint>

namespace GameConfig {
struct Color {
    std::uint8_t red;
    std::uint8_t green;
    std::uint8_t blue;
    std::uint8_t alpha;
};

inline constexpr int WindowWidth = 1280;
inline constexpr int WindowHeight = 720;
inline constexpr Color BackgroundColor{25, 25, 35, 255};
}

int RunGame();
