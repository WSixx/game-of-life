#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#include "board.h"

int main(void) {
    Board board;

    size_t width = 200;
    size_t height = 100;

    size_t x = 50;
    size_t y = 30;

    if (!create_board(&board, width, height)) {
        printf("Erro ao criar board");
        destroy_board(&board);
        return EXIT_FAILURE;
    }
    if (!write_board(&board, x, y, 1)) {
        printf("Erro ao escrever no board");
        destroy_board(&board);
        return EXIT_FAILURE;
    }

    uint8_t out_cell;

    if (!read_board(&board, x, y, &out_cell)) {
        printf("Erro ao ler no board");
        destroy_board(&board);
        return EXIT_FAILURE;
    }

    destroy_board(&board);

    return EXIT_SUCCESS;
}