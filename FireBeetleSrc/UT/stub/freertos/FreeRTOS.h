#pragma once

#include <portdef.h>
#include <xtask.h>
#include <xsemaphore.h>

#define pdMS_TO_TICKS(xTimeInMs) xTimeInMs

void delay(uint64_t time);
