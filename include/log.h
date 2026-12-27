#ifndef LOG_H
#define LOG_H

#include <stdio.h>

#define DEBUG_ENABLED false  // 1 = liga, 0 = desliga

#define LOG(fmt, ...)                                             \
    do {                                                          \
        if (DEBUG_ENABLED) {                                      \
            printf("[DBG] " fmt "\n" __VA_OPT__(, ) __VA_ARGS__); \
        }                                                         \
    } while (0)

#endif