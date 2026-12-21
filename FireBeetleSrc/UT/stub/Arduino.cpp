#include <Arduino.h>

#include <chrono>
#include <thread>

uint64_t millis() {
    using namespace std::chrono;
    static const auto start = steady_clock::now();
    return duration_cast<milliseconds>(steady_clock::now() - start).count();
}