#include "simulation.h"

#include <stddef.h>
#include <stdint.h>

#include "board.h"
#include "log.h"

static constexpr uint8_t MOORE_NEIGHBORS[8][2] = {
    {0, 0}, {1, 0}, {2, 0},  // Linha de cima: (-1,-1), (0,-1), (+1,-1)
    {0, 1}, {2, 1},          // Mesma linha:   (-1, 0),         (+1, 0)
    {0, 2}, {1, 2}, {2, 2},  // Linha de baixo:(-1,+1), (0,+1), (+1,+1)
};

/**
 * @brief
 * evitar wrap-around -> (x + width - 1) % width
 * 0 = anterior, 1 = mesmo, 2 = próximo
 *
 * out_cell -> 0 morto <> 1 -> vivo
 **/
static size_t count_moore_neighbors(const Board* board, size_t x, size_t y) {
    if (board == nullptr || board->width == 0 || board->height == 0) {
        LOG("Falha ao iniciar contagem de moore");
        return 0;
    }

    size_t count = 0;

    for (size_t i = 0; i < 8; i++) {
        size_t nx = (x + board->width + MOORE_NEIGHBORS[i][0] - 1) % board->width;
        size_t ny = (y + board->height + MOORE_NEIGHBORS[i][1] - 1) % board->height;
        uint8_t out_cell = 0;
        if (!read_board(board, nx, ny, &out_cell)) {
            LOG("Falha ler board na contagem de moore nx:%zu ny:%zu", nx, ny);
            return count;
        }
        if (out_cell == 1) {
            count++;
            LOG("Inc count: %zu | nx:%zu ny:%zu", count, nx, ny);
        }
    }

    LOG("Count: %zu", count);
    return count;
}

bool simulation_init(Simulation* simulation, size_t width, size_t height) {
    if (simulation == nullptr) {
        LOG("Falha ao iniciar simulation");
        return false;
    }

    Board board = {};
    Board next_board = {};

    simulation->board = board;
    simulation->board_next = next_board;
    simulation->gen_count = 0;

    if (!create_board(&simulation->board, width, height)) {
        LOG("Falha ao create_board simulation");

        return false;
    }
    if (!create_board(&simulation->board_next, width, height)) {
        LOG("Falha ao create_board next simulation");
        destroy_board(&simulation->board);
        return false;
    }
    return true;
}

/**
 * @brief celula viva sobrevive com 2 ou 3 vizinhos; celula morta nasce com exatamente 3;
 * nos demais casos fica 0
 *
 */
bool simulation_advance(Simulation* simulation) {
    if (simulation == nullptr) {
        LOG("Falha ao iniciar simulation_advance");
        return false;
    }

    if (simulation->board.width == 0 || simulation->board.height == 0) {
        LOG("simulation_advance: tamanhos invalidos");
        return false;
    }

    for (size_t y = 0; y < simulation->board.height; y++) {
        for (size_t x = 0; x < simulation->board.width; x++) {
            size_t count = count_moore_neighbors(&simulation->board, x, y);
            uint8_t out_cell_local = 0;
            if (!read_board(&simulation->board, x, y, &out_cell_local)) {
                return false;
            }

            uint8_t write_cell = 0;
            if (out_cell_local == 0 && count == 3) {
                write_cell = 1;  // nasce
            } else if (out_cell_local != 0 && (count == 2 || count == 3)) {
                write_cell = 1;  // sobrevive
            } else {
                write_cell = 0;  // morre
            }
            if (!write_board(&simulation->board_next, x, y, write_cell)) {
                return false;
            }
            LOG("Celula escrita: %d | x:%zu y:%zu", write_cell, x, y);
        }
    }
    Board temp = simulation->board;
    simulation->board = simulation->board_next;
    simulation->board_next = temp;
    simulation->gen_count++;

    LOG("Gen count: %zu", simulation->gen_count);
    return true;
}

void simulation_destroy(Simulation* simulation) {
    if (simulation == nullptr) {
        return;
    }
    destroy_board(&simulation->board);
    destroy_board(&simulation->board_next);
    simulation->gen_count = 0;
}