#pragma once

#include <cstdint>

using TickType_t = uint32_t;
using BaseType_t = int32_t;
using UBaseType_t = uint32_t;
using StackType_t = uint32_t;
using configSTACK_DEPTH_TYPE = StackType_t;

constexpr TickType_t portMAX_DELAY = 0xffffffffUL;
constexpr BaseType_t pdTRUE = 1;
constexpr BaseType_t pdFALSE = 0;
constexpr BaseType_t pdPASS = pdTRUE;