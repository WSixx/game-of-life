#ifndef SIMULATION_H
#define SIMULATION_H

#include <stddef.h>

#include "board.h"

typedef struct {
    Board board;
    Board board_next;
    size_t gen_count;

} Simulation;

[[nodiscard]] bool simulation_init(Simulation* simulation, size_t width, size_t height);
[[nodiscard]] bool simulation_advance(Simulation* simulation);
void simulation_destroy(Simulation* simulation);

#endif