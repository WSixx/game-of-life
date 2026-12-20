#include "board.h"

#include <stdckdint.h>
#include <stddef.h>
#include <stdlib.h>

/**
 * @brief
 * stdckdint -> retorna true se houve overflow -> recomendado
 * Exemplo manual Antes C23:
 *
 *#include <limits.h>
 *
 * bool safe_mul_size(size_t a, size_t b, size_t *res) {
 *   if (a > 0 && b > SIZE_MAX / a) {
 *      return true; // Overflow
 *   }
 *   *res = a * b;
 *   return false;
 * }
 *
 **/
bool create_board(Board* board, size_t width, size_t height) {
    if (board == nullptr) {
        return false;
    }

    board->cells = nullptr;
    board->width = 0;
    board->height = 0;

    size_t result = 0;

    if (ckd_mul(&result, width, height)) {
        return false;  // overflow
    }
    if (result == 0) {
        return false;
    }

    board->cells = calloc(result, sizeof(*board->cells));
    if (board->cells == nullptr) {
        return false;
    }
    board->width = width;
    board->height = height;

    return true;
}

bool write_board(Board* board, size_t x, size_t y, uint8_t state) {
    if (board == nullptr || board->cells == nullptr) {
        return false;
    }

    size_t board_w = board->width;
    size_t board_h = board->height;

    if (x >= board_w || y >= board_h) {
        return false;
    }

    board->cells[y * board_w + x] = state;

    return true;
}

bool read_board(const Board* board, size_t x, size_t y, uint8_t* out) {
    if (board == nullptr || board->cells == nullptr || out == nullptr) {
        return false;
    }

    size_t board_w = board->width;
    size_t board_h = board->height;

    if (x >= board_w || y >= board_h) {
        return false;
    }

    *out = board->cells[y * board_w + x];

    return true;
}

void destroy_board(Board* board) {
    if (board == nullptr) {
        return;
    }
    free(board->cells);
    board->cells = nullptr;
    board->height = 0;
    board->width = 0;
}
