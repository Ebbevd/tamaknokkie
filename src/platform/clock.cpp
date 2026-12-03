#include "clock.h"

Clock::Clock() {
    restart();
}

void Clock::restart() {
    startTime = std::chrono::steady_clock::now();
}

double Clock::getElapsedSeconds() const {
    auto now = std::chrono::steady_clock::now();

    std::chrono::duration<double> elapsed = now - startTime;

    return elapsed.count();
}

double Clock::getElapsedMilliseconds() const {
    return getElapsedSeconds() * 1000.0;
}