#pragma once

#include <chrono>

namespace neurovis
{
class FPSCounter final
{
public:
    FPSCounter();

    float Tick();

    [[nodiscard]] float FPS() const;
    [[nodiscard]] float FrameTimeMs() const;

private:
    using Clock = std::chrono::steady_clock;

    Clock::time_point lastFrameTime_;
    float fps_{0.0F};
    float frameTimeMs_{0.0F};
    float accumulatedSeconds_{0.0F};
    int frameCount_{0};
};
}
