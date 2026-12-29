#include "patterns.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>

#include "board.h"

typedef struct {
    uint8_t dx;
    uint8_t dy;
} Offset;

static constexpr Offset BLINKER[] = {
    {0, 0},
    {1, 0},
    {2, 0},
};

static constexpr Offset GLIDER[] = {{1, 0}, {2, 1}, {0, 2}, {1, 2}, {2, 2}};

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
        case PATTERN_BLINKER:
            offset = BLINKER;
            count_cells = sizeof(BLINKER) / sizeof(BLINKER[0]);
            break;
        case PATTERN_GLIDER:
            offset = GLIDER;
            count_cells = sizeof(GLIDER) / sizeof(GLIDER[0]);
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