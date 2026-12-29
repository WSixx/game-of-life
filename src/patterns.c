#include "patterns.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "board.h"

typedef struct {
    uint8_t dx;
    uint8_t dy;
} Offset;

#define ARRAY_LEN(arr) (sizeof(arr) / sizeof((arr)[0]))

// --- Vidas estáticas (Still lifes) ---

// 2x2
static constexpr Offset BLOCK[] = {
    {0, 0},
    {1, 0},
    {0, 1},
    {1, 1},
};

// 4x3
static constexpr Offset BEEHIVE[] = {
    {1, 0}, {2, 0}, {0, 1}, {3, 1}, {1, 2}, {2, 2},
};

// 4x4
static constexpr Offset LOAF[] = {
    {1, 0}, {2, 0}, {0, 1}, {3, 1}, {1, 2}, {3, 2}, {2, 3},
};

// 3x3
static constexpr Offset BOAT[] = {
    {0, 0}, {1, 0}, {0, 1}, {2, 1}, {1, 2},
};

// 3x3
static constexpr Offset TUB[] = {
    {1, 0},
    {0, 1},
    {2, 1},
    {1, 2},
};

// --- Osciladores (Oscillators) ---

// 3x1, período 2
static constexpr Offset BLINKER[] = {
    {0, 0},
    {1, 0},
    {2, 0},
};

// 4x2, período 2
static constexpr Offset TOAD[] = {
    {1, 0}, {2, 0}, {3, 0}, {0, 1}, {1, 1}, {2, 1},
};

// 4x4, período 2
static constexpr Offset BEACON[] = {
    {0, 0}, {1, 0}, {0, 1}, {1, 1}, {2, 2}, {3, 2}, {2, 3}, {3, 3},
};

// 13x13, período 3
static constexpr Offset PULSAR[] = {
    {2, 0},  {3, 0},   {4, 0},  {8, 0},  {9, 0},  {10, 0}, {0, 2},  {5, 2},
    {7, 2},  {12, 2},  {0, 3},  {5, 3},  {7, 3},  {12, 3}, {0, 4},  {5, 4},
    {7, 4},  {12, 4},  {2, 5},  {3, 5},  {4, 5},  {8, 5},  {9, 5},  {10, 5},
    {2, 7},  {3, 7},   {4, 7},  {8, 7},  {9, 7},  {10, 7}, {0, 8},  {5, 8},
    {7, 8},  {12, 8},  {0, 9},  {5, 9},  {7, 9},  {12, 9}, {0, 10}, {5, 10},
    {7, 10}, {12, 10}, {2, 12}, {3, 12}, {4, 12}, {8, 12}, {9, 12}, {10, 12},
};

// 10x3, período 15
static constexpr Offset PENTADECATHLON[] = {
    {2, 0}, {7, 0}, {0, 1}, {1, 1}, {3, 1}, {4, 1},
    {5, 1}, {6, 1}, {8, 1}, {9, 1}, {2, 2}, {7, 2},
};

// --- Naves (Spaceships) ---

// 3x3, período 4 (diagonal)
static constexpr Offset GLIDER[] = {{1, 0}, {2, 1}, {0, 2}, {1, 2}, {2, 2}};

// Lightweight spaceship: 5x4, período 4 (horizontal para a direita)
static constexpr Offset LWSS[] = {
    {0, 0}, {3, 0}, {4, 1}, {0, 2}, {4, 2}, {1, 3}, {2, 3}, {3, 3}, {4, 3},
};

// Middleweight spaceship: 6x5, período 4 (horizontal para a direita)
static constexpr Offset MWSS[] = {
    {2, 0}, {0, 1}, {4, 1}, {5, 2}, {0, 3}, {5, 3},
    {1, 4}, {2, 4}, {3, 4}, {4, 4}, {5, 4},
};

// Heavyweight spaceship: 7x5, período 4 (horizontal para a direita)
static constexpr Offset HWSS[] = {
    {2, 0}, {3, 0}, {0, 1}, {5, 1}, {6, 2}, {0, 3}, {6, 3},
    {1, 4}, {2, 4}, {3, 4}, {4, 4}, {5, 4}, {6, 4},
};

// --- Matusaléns (Methuselahs) ---

// 3x3, estabiliza na geração 1103
static constexpr Offset R_PENTOMINO[] = {
    {1, 0}, {2, 0}, {0, 1}, {1, 1}, {1, 2},
};

// 8x3, desaparece completamente na geração 130
static constexpr Offset DIEHARD[] = {
    {6, 0}, {0, 1}, {1, 1}, {1, 2}, {5, 2}, {6, 2}, {7, 2},
};

// 7x3, estabiliza na geração 5206
static constexpr Offset ACORN[] = {
    {1, 0}, {3, 1}, {0, 2}, {1, 2}, {4, 2}, {5, 2}, {6, 2},
};

// --- Canhões (Guns) ---

// 36x9, dispara um glider a cada 30 gerações
static constexpr Offset GOSPER_GLIDER_GUN[] = {
    // Bloco esquerdo
    {0, 4},
    {1, 4},
    {0, 5},
    {1, 5},
    // Lançadeira esquerda
    {10, 4},
    {10, 5},
    {10, 6},
    {11, 3},
    {11, 7},
    {12, 2},
    {12, 8},
    {13, 2},
    {13, 8},
    {14, 5},
    {15, 3},
    {15, 7},
    {16, 4},
    {16, 5},
    {16, 6},
    {17, 5},
    // Lançadeira direita
    {20, 2},
    {20, 3},
    {20, 4},
    {21, 2},
    {21, 3},
    {21, 4},
    {22, 1},
    {22, 5},
    {24, 0},
    {24, 1},
    {24, 5},
    {24, 6},
    // Bloco direito
    {34, 2},
    {35, 2},
    {34, 3},
    {35, 3},
};

bool set_pattern(Board* board, Pattern pattern, size_t origin_x, size_t origin_y) {
    if (board == nullptr) {
        return false;
    }
    size_t b_w = board->width;
    size_t b_h = board->height;
    if (b_w == 0 || b_h == 0) {
        return false;
    }

    if (origin_x > (b_w - 1) || origin_y > (b_h - 1)) {
        return false;
    }

    const Offset* offset = nullptr;
    size_t count_cells = 0;

    switch (pattern) {
        case PATTERN_BLOCK:
            offset = BLOCK;
            count_cells = ARRAY_LEN(BLOCK);
            break;
        case PATTERN_BEEHIVE:
            offset = BEEHIVE;
            count_cells = ARRAY_LEN(BEEHIVE);
            break;
        case PATTERN_LOAF:
            offset = LOAF;
            count_cells = ARRAY_LEN(LOAF);
            break;
        case PATTERN_BOAT:
            offset = BOAT;
            count_cells = ARRAY_LEN(BOAT);
            break;
        case PATTERN_TUB:
            offset = TUB;
            count_cells = ARRAY_LEN(TUB);
            break;
        case PATTERN_BLINKER:
            offset = BLINKER;
            count_cells = ARRAY_LEN(BLINKER);
            break;
        case PATTERN_TOAD:
            offset = TOAD;
            count_cells = ARRAY_LEN(TOAD);
            break;
        case PATTERN_BEACON:
            offset = BEACON;
            count_cells = ARRAY_LEN(BEACON);
            break;
        case PATTERN_PULSAR:
            offset = PULSAR;
            count_cells = ARRAY_LEN(PULSAR);
            break;
        case PATTERN_PENTADECATHLON:
            offset = PENTADECATHLON;
            count_cells = ARRAY_LEN(PENTADECATHLON);
            break;
        case PATTERN_GLIDER:
            offset = GLIDER;
            count_cells = ARRAY_LEN(GLIDER);
            break;
        case PATTERN_LWSS:
            offset = LWSS;
            count_cells = ARRAY_LEN(LWSS);
            break;
        case PATTERN_MWSS:
            offset = MWSS;
            count_cells = ARRAY_LEN(MWSS);
            break;
        case PATTERN_HWSS:
            offset = HWSS;
            count_cells = ARRAY_LEN(HWSS);
            break;
        case PATTERN_R_PENTOMINO:
            offset = R_PENTOMINO;
            count_cells = ARRAY_LEN(R_PENTOMINO);
            break;
        case PATTERN_DIEHARD:
            offset = DIEHARD;
            count_cells = ARRAY_LEN(DIEHARD);
            break;
        case PATTERN_ACORN:
            offset = ACORN;
            count_cells = ARRAY_LEN(ACORN);
            break;
        case PATTERN_GOSPER_GLIDER_GUN:
            offset = GOSPER_GLIDER_GUN;
            count_cells = ARRAY_LEN(GOSPER_GLIDER_GUN);
            break;
        default:
            return false;
    }

    for (size_t i = 0; i < count_cells; i++) {
        size_t result_x = (origin_x + offset[i].dx) % b_w;
        size_t result_y = (origin_y + offset[i].dy) % b_h;
        if (!write_board(board, result_x, result_y, 1)) {
            return false;
        }
    }

    return true;
}

bool fill_random_cells(Board* board, uint8_t density) {
    if (board == nullptr) {
        return false;
    }
    if (density > 100) {
        return false;
    }
    if (board->width == 0 || board->height == 0) {
        return false;
    }

    for (size_t y = 0; y < board->height; y++) {
        for (size_t x = 0; x < board->width; x++) {
            uint8_t state = (uint8_t)((rand() % 100) + 1);
            if (!write_board(board, x, y, (state <= density) ? 1 : 0)) {
                return false;
            }
        }
    }
    return true;
}