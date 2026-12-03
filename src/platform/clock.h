#include <chrono>

class Clock {
    public:
        Clock();
        double getElapsedSeconds() const;
        double getElapsedMilliseconds() const;

        void restart();

    private:
        std::chrono::steady_clock::time_point startTime;

};