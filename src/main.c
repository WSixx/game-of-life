#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "simulation.h"

int main(void) {
    Simulation simulation;

    size_t width = 5;
    size_t height = 5;

    if (!simulation_init(&simulation, width, height)) {
        return EXIT_FAILURE;
    }

    if (!write_board(&simulation.board, 1, 2, 1)) {
        printf("Erro ao escrever no board");
        simulation_destroy(&simulation);
        return EXIT_FAILURE;
    }
    if (!write_board(&simulation.board, 2, 2, 1)) {
        printf("Erro ao escrever no board");
        simulation_destroy(&simulation);
        return EXIT_FAILURE;
    }
    if (!write_board(&simulation.board, 3, 2, 1)) {
        printf("Erro ao escrever no board");
        simulation_destroy(&simulation);
        return EXIT_FAILURE;
    }

    if (!simulation_advance(&simulation)) {
        simulation_destroy(&simulation);
        return EXIT_FAILURE;
    }

    simulation_destroy(&simulation);
    return EXIT_SUCCESS;
}