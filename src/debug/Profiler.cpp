#include "debug/Profiler.h"

namespace neurovis
{
Profiler::Profiler()
    : frameStart_(Clock::now())
{
}

void Profiler::BeginFrame()
{
    frameStart_ = Clock::now();
}

void Profiler::EndFrame()
{
    const std::chrono::duration<float, std::milli> elapsed = Clock::now() - frameStart_;
    lastFrameCpuMs_ = elapsed.count();
}

float Profiler::LastFrameCpuMs() const
{
    return lastFrameCpuMs_;
}
}
