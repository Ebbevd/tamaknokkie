#include "clock.h"

Clock::Clock() {
    restart();
}

// Get elapsed seconds AND reset clock
double Clock::restart()
{
    auto now = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed = now - startTime;

    startTime = now;

    return elapsed.count();
}

double Clock::getElapsedSeconds() const {
    auto now = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed = now - startTime;

    return elapsed.count();
}

double Clock::getElapsedMilliseconds() const {
    return getElapsedSeconds() * 1000.0;
}