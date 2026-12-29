#ifndef PATTERNS_H
#define PATTERNS_H

#include <stddef.h>
#include <stdint.h>

#include "board.h"

typedef enum : uint8_t {
    // Vidas estáticas
    PATTERN_BLOCK,
    PATTERN_BEEHIVE,
    PATTERN_LOAF,
    PATTERN_BOAT,
    PATTERN_TUB,

    // Osciladores
    PATTERN_BLINKER,
    PATTERN_TOAD,
    PATTERN_BEACON,
    PATTERN_PULSAR,
    PATTERN_PENTADECATHLON,

    // Naves (Spaceships)
    PATTERN_GLIDER,
    PATTERN_LWSS,
    PATTERN_MWSS,
    PATTERN_HWSS,

    // Matusaléns (Methuselahs)
    PATTERN_R_PENTOMINO,
    PATTERN_DIEHARD,
    PATTERN_ACORN,

    // Canhões (Guns)
    PATTERN_GOSPER_GLIDER_GUN,
} Pattern;

[[nodiscard]] bool set_pattern(Board* board, Pattern pattern, size_t origin_x,
                               size_t origin_y);

[[nodiscard]] bool fill_random_cells(Board* board, uint8_t density);

#endif