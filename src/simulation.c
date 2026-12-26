#include "simulation.h"

#include "board.h"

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

void simulation_destroy(Simulation* simulation) {
    if (simulation == nullptr) {
        return;
    }
    destroy_board(&simulation->board);
    destroy_board(&simulation->board_next);
    simulation->gen_count = 0;
}