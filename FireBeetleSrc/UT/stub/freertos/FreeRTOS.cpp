#include <FreeRTOS.h>

#include <chrono>
#include <thread>

void delay(uint64_t time) {
    std::this_thread::sleep_for(std::chrono::milliseconds(time));
}

