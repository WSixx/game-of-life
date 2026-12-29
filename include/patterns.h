#ifndef PATTERNS_H
#define PATTERNS_H

#include <stddef.h>
#include <stdint.h>

#include "board.h"

typedef enum : uint8_t { PATTERN_BLINKER, PATTERN_GLIDER } Pattern;

[[nodiscard]] bool set_pattern(Board* board, Pattern pattern, size_t origin_x,
                               size_t origin_y);

[[nodiscard]] bool fill_random_cells(Board* board, uint8_t density);

#endif