#pragma once

#include <SDL3/SDL.h>

#include <deque>

class DoublePendulum {
public:
    DoublePendulum();

    void Update(const bool* keys, float dt, int windowWidth, int windowHeight);
    void Render(SDL_Renderer* renderer, int windowWidth, int windowHeight) const;

private:
    struct State {
        float angle1;
        float angle2;
        float velocity1;
        float velocity2;
    };

    static State Derivative(const State& state);
    static State AddScaled(const State& state, const State& derivative, float scale);

    void Reset();
    void AddTrailPoint(int windowWidth, int windowHeight);

    State state_;
    std::deque<SDL_FPoint> trail_;
    float trailTimer_ = 0.0f;
    bool paused_ = false;

    inline static constexpr float firstLength_ = 150.0f;
    inline static constexpr float secondLength_ = 150.0f;
};
