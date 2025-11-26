#include <iostream>
#include <chrono>

namespace Utilities
{

    class Timer {
    private:
        std::chrono::time_point<std::chrono::high_resolution_clock> start_time;

    public:
        // Constructor starts the timer
        Timer() : start_time(std::chrono::high_resolution_clock::now()) {}

        // Returns the elapsed time in milliseconds
        float elapsed_seconds() const {
            auto end_time = std::chrono::high_resolution_clock::now();
            auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end_time - start_time);
            return duration.count() / 1000.0;
        }
    };

}