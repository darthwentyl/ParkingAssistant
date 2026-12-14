#include "src/helpers/Mutex.h"

namespace mw { namespace helpers {

Mutex::Mutex()
    : mutex{nullptr}
{}

void Mutex::lock() {
    if (mutex == nullptr) {
        mutex = xSemaphoreCreateMutex();
    }
    if (mutex != nullptr) {
        xSemaphoreTake(mutex, portMAX_DELAY);
    }
}

void Mutex::unlock() {
    if (mutex != nullptr) {
        xSemaphoreGive(mutex);
    }
}

MutexGuard::MutexGuard(Mutex& mutex_)
    : mutex{mutex_}
{
    mutex.lock();
}

MutexGuard::~MutexGuard() {
    mutex.unlock();
}

} } // mw::helpers