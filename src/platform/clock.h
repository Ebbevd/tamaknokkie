#include <chrono>

class Clock {
    public:
        Clock();
        double getElapsedSeconds() const;
        double getElapsedMilliseconds() const;
        double restart();
        // Rest timer
        void startRestTimer(int time);
        bool isRestFinished() const;


    private:
        std::chrono::steady_clock::time_point startTime;
        std::chrono::steady_clock::time_point restEndTime;

};