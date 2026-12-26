#include "simulation.h"

#include <stddef.h>
#include <stdint.h>

#include "board.h"

static constexpr uint8_t MOORE_NEIGHBORS[8][2] = {
    {0, 0}, {1, 0}, {2, 0},  // Linha de cima: (-1,-1), (0,-1), (+1,-1)
    {0, 1}, {2, 1},          // Mesma linha:   (-1, 0),         (+1, 0)
    {0, 2}, {1, 2}, {2, 2},  // Linha de baixo:(-1,+1), (0,+1), (+1,+1)
};

/**
 * @brief
 * evitar wrap-around -> (x + width - 1) % width
 * 0 = anterior, 1 = mesmo, 2 = próximo
 * out_cell -> 0 morto <> 1 -> vivo
 **/
static size_t count_moore_neighbors(const Board* board, size_t x, size_t y) {
    if (board == nullptr || board->width == 0 || board->height == 0) {
        return 0;
    }

    size_t count = 0;

    for (size_t i = 0; i < 8; i++) {
        size_t nx = (x + board->width + MOORE_NEIGHBORS[i][0] - 1) % board->width;
        size_t ny = (y + board->height + MOORE_NEIGHBORS[i][1] - 1) % board->height;
        uint8_t out_cell = 0;
        if (!read_board(board, nx, ny, &out_cell)) {
            return count;
        }
        if (out_cell == 1) {
            count++;
        }
    }

    return count;
}

bool simulation_init(Simulation* simulation, size_t width, size_t height) {
    if (simulation == nullptr) {
        return false;
    }

    Board board = {};
    Board next_board = {};

    simulation->board = board;
    simulation->board_next = next_board;
    simulation->gen_count = 0;

    if (!create_board(&simulation->board, width, height)) {
        return false;
    }
    if (!create_board(&simulation->board_next, width, height)) {
        destroy_board(&simulation->board);
        return false;
    }
    return true;
}

bool simulation_advance(Simulation* simulation) { return true; }

void simulation_destroy(Simulation* simulation) {
    if (simulation == nullptr) {
        return;
    }
    destroy_board(&simulation->board);
    destroy_board(&simulation->board_next);
    simulation->gen_count = 0;
}