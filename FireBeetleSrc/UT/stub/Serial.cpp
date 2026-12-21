#include <Serial.h>
#include <iostream>

#include <SerialStaticMock.h>

using namespace mocks;

void SerialClass::begin([[maybe_unused]] uint32_t baud) {

}

void SerialClass::println(const char* text) {
    std::cout << text << std::endl;
}

SerialClass::operator bool() const {
    return SerialStaticMock::get().isConnected();
}

SerialClass Serial;