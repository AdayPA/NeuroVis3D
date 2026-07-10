#include "debug/FPSCounter.h"

namespace neurovis
{
FPSCounter::FPSCounter()
    : lastFrameTime_(Clock::now())
{
}

float FPSCounter::Tick()
{
    const Clock::time_point now = Clock::now();
    const std::chrono::duration<float> delta = now - lastFrameTime_;
    lastFrameTime_ = now;

    const float deltaSeconds = delta.count();
    frameTimeMs_ = deltaSeconds * 1000.0F;
    accumulatedSeconds_ += deltaSeconds;
    ++frameCount_;

    if (accumulatedSeconds_ >= 0.5F)
    {
        fps_ = static_cast<float>(frameCount_) / accumulatedSeconds_;
        frameCount_ = 0;
        accumulatedSeconds_ = 0.0F;
    }

    return deltaSeconds;
}

float FPSCounter::FPS() const
{
    return fps_;
}

float FPSCounter::FrameTimeMs() const
{
    return frameTimeMs_;
}
}
