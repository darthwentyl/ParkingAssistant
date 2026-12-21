#pragma once

#include <functional>
#include <portdef.h>


struct tskTaskControlBlock {

};

using TaskHandle_t = tskTaskControlBlock*;
using TaskFunction_t = std::function<void(void*)>;

void vTaskDelete(TaskHandle_t xTask);

BaseType_t xTaskCreate(
    TaskFunction_t pxTaskCode,
    const char* const pcName,
    const configSTACK_DEPTH_TYPE usStackDepth,
    void* const pvParameters,
    UBaseType_t uxPriority,
    TaskHandle_t* const pxCreatedTask);