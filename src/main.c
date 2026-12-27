#include <signal.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <threads.h>
#include <time.h>

#include "board.h"
#include "render.h"
#include "simulation.h"

static volatile sig_atomic_t running = 1;

static void sleep_ms(long ms);
static void handle_sigint(int sig);

int main(void) {
    if (signal(SIGINT, handle_sigint) == SIG_ERR) {
        return EXIT_FAILURE;
    }

    Simulation simulation;

    size_t width = 15;
    size_t height = 15;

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

    if (!render_init()) {
        simulation_destroy(&simulation);
        return EXIT_FAILURE;
    }

    while (running) {
        if (!simulation_advance(&simulation)) {
            render_destroy();
            simulation_destroy(&simulation);
            return EXIT_FAILURE;
        }
        if (!render_board(&simulation.board, simulation.gen_count)) {
            render_destroy();
            simulation_destroy(&simulation);
            return EXIT_FAILURE;
        }
        sleep_ms(200);
    }

    render_destroy();
    simulation_destroy(&simulation);
    return EXIT_SUCCESS;
}

static void handle_sigint(int sig) {
    (void)sig;
    running = 0;
}

static void sleep_ms(long ms) {
    if (ms <= 0) {
        return;
    }
    struct timespec req = {.tv_sec = ms / 1000, .tv_nsec = (ms % 1000) * 1000000L};
    thrd_sleep(&req, nullptr);
}