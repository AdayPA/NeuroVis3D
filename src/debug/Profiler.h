#pragma once

#include <chrono>

namespace neurovis
{
class Profiler final
{
public:
    Profiler();

    void BeginFrame();
    void EndFrame();

    [[nodiscard]] float LastFrameCpuMs() const;

private:
    using Clock = std::chrono::steady_clock;

    Clock::time_point frameStart_;
    float lastFrameCpuMs_{0.0F};
};
}
