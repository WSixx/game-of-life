
#ifndef BOARD_H
#define BOARD_H

#include <stddef.h>
#include <stdint.h>

/**
 * 2d -> 1d = (y * width + x)
 */

typedef struct {
    uint8_t* cells;
    size_t width;
    size_t height;
} Board;

[[nodiscard]] bool create_board(Board* board, size_t width, size_t height);
void destroy_board(Board* board);
[[nodiscard]] bool write_board(Board* board, size_t x, size_t y, uint8_t state);
[[nodiscard]] bool read_board(const Board* board, size_t x, size_t y, uint8_t* out);

#endif