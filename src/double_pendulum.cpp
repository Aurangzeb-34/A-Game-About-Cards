#include "double_pendulum.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace {
constexpr float Pi = 3.14159265358979323846f;
constexpr float Gravity = 980.0f;
constexpr float Damping = 0.0008f;
constexpr float TrailInterval = 1.0f / 60.0f;

void DrawCircle(SDL_Renderer* renderer, float centerX, float centerY, float radius) {
    constexpr int segments = 24;
    SDL_FPoint points[segments + 1];

    for (int i = 0; i < segments; ++i) {
        const float angle = (2.0f * Pi * i) / segments;
        points[i] = {
            centerX + std::cos(angle) * radius,
            centerY + std::sin(angle) * radius
        };
    }
    points[segments] = points[0];

    SDL_RenderLines(renderer, points, segments + 1);
}
}

DoublePendulum::DoublePendulum()
    : state_{2.0f, 2.2f, 0.0f, 0.0f} {}

DoublePendulum::State DoublePendulum::AddScaled(
    const State& state,
    const State& derivative,
    float scale
) {
    return {
        state.angle1 + derivative.angle1 * scale,
        state.angle2 + derivative.angle2 * scale,
        state.velocity1 + derivative.velocity1 * scale,
        state.velocity2 + derivative.velocity2 * scale
    };
}

DoublePendulum::State DoublePendulum::Derivative(const State& state) {
    constexpr float mass1 = 1.0f;
    constexpr float mass2 = 1.0f;
    const float length1 = firstLength_;
    const float length2 = secondLength_;
    const float difference = state.angle1 - state.angle2;
    const float sinDifference = std::sin(difference);
    const float sin1 = std::sin(state.angle1);
    const float sin2 = std::sin(state.angle2);
    const float denominator = 2.0f - sinDifference * sinDifference;

    const float acceleration1 = (
        -Gravity * (2.0f * mass1 + mass2) * sin1
        - mass2 * Gravity * std::sin(state.angle1 - 2.0f * state.angle2)
        - 2.0f * sinDifference * mass2
            * (state.velocity2 * state.velocity2 * length2
               + state.velocity1 * state.velocity1 * length1 * std::cos(difference))
    ) / (length1 * denominator);

    const float acceleration2 = (
        2.0f * sinDifference
        * (state.velocity1 * state.velocity1 * length1 * (mass1 + mass2)
           + Gravity * (mass1 + mass2) * std::cos(state.angle1)
           + state.velocity2 * state.velocity2 * length2 * mass2 * std::cos(difference))
    ) / (length2 * denominator);

    return {
        state.velocity1,
        state.velocity2,
        acceleration1 - Damping * state.velocity1,
        acceleration2 - Damping * state.velocity2
    };
}

void DoublePendulum::Reset() {
    state_ = {2.0f, 2.2f, 0.0f, 0.0f};
    trail_.clear();
}

void DoublePendulum::AddTrailPoint(int windowWidth, int windowHeight) {
    const float pivotX = windowWidth * 0.75f;
    const float pivotY = windowHeight * 0.28f;
    const float jointX = pivotX + firstLength_ * std::sin(state_.angle1);
    const float jointY = pivotY + firstLength_ * std::cos(state_.angle1);
    const float endX = jointX + secondLength_ * std::sin(state_.angle2);
    const float endY = jointY + secondLength_ * std::cos(state_.angle2);

    trail_.push_back({endX, endY});
    if (trail_.size() > 180) {
        trail_.pop_front();
    }
}

void DoublePendulum::Update(
    const bool* keys,
    float dt,
    int windowWidth,
    int windowHeight
) {
    static bool resetPressed = false;
    static bool pausePressed = false;

    if (keys[SDL_SCANCODE_R] && !resetPressed) {
        Reset();
    }
    resetPressed = keys[SDL_SCANCODE_R];

    if (keys[SDL_SCANCODE_P] && !pausePressed) {
        paused_ = !paused_;
    }
    pausePressed = keys[SDL_SCANCODE_P];

    if (paused_) return;

    float remaining = dt;
    while (remaining > 0.0f) {
        const float step = std::min(remaining, 1.0f / 240.0f);

        const State k1 = Derivative(state_);
        const State k2 = Derivative(AddScaled(state_, k1, step * 0.5f));
        const State k3 = Derivative(AddScaled(state_, k2, step * 0.5f));
        const State k4 = Derivative(AddScaled(state_, k3, step));

        state_.angle1 += (step / 6.0f) * (
            k1.angle1 + 2.0f * k2.angle1 + 2.0f * k3.angle1 + k4.angle1
        );
        state_.angle2 += (step / 6.0f) * (
            k1.angle2 + 2.0f * k2.angle2 + 2.0f * k3.angle2 + k4.angle2
        );
        state_.velocity1 += (step / 6.0f) * (
            k1.velocity1 + 2.0f * k2.velocity1 + 2.0f * k3.velocity1 + k4.velocity1
        );
        state_.velocity2 += (step / 6.0f) * (
            k1.velocity2 + 2.0f * k2.velocity2 + 2.0f * k3.velocity2 + k4.velocity2
        );

        remaining -= step;
    }

    trailTimer_ += dt;
    if (trailTimer_ >= TrailInterval) {
        trailTimer_ = 0.0f;
        AddTrailPoint(windowWidth, windowHeight);
    }
}

void DoublePendulum::Render(
    SDL_Renderer* renderer,
    int windowWidth,
    int windowHeight
) const {
    if (!trail_.empty()) {
        SDL_SetRenderDrawColor(renderer, 255, 170, 80, 110);
        std::vector<SDL_FPoint> trail(trail_.begin(), trail_.end());
        SDL_RenderLines(renderer, trail.data(), static_cast<int>(trail.size()));
    }

    const float pivotX = windowWidth * 0.75f;
    const float pivotY = windowHeight * 0.28f;
    const float jointX = pivotX + firstLength_ * std::sin(state_.angle1);
    const float jointY = pivotY + firstLength_ * std::cos(state_.angle1);
    const float endX = jointX + secondLength_ * std::sin(state_.angle2);
    const float endY = jointY + secondLength_ * std::cos(state_.angle2);

    SDL_SetRenderDrawColor(renderer, 235, 235, 245, 255);
    SDL_RenderLine(renderer, pivotX, pivotY, jointX, jointY);
    SDL_RenderLine(renderer, jointX, jointY, endX, endY);

    SDL_SetRenderDrawColor(renderer, 255, 125, 90, 255);
    DrawCircle(renderer, pivotX, pivotY, 8.0f);
    DrawCircle(renderer, jointX, jointY, 12.0f);

    SDL_SetRenderDrawColor(renderer, 90, 220, 180, 255);
    DrawCircle(renderer, endX, endY, 14.0f);
}
