#include "render.h"

#include <stdint.h>
#include <stdio.h>

#include "log.h"

/**
 * @brief
 *   Sequência ANSI      Efeito no terminal
 *   \x1b[2J             Limpa toda a tela
 *   \x1b[H              Reposiciona o cursor no canto superior esquerdo
 *   \x1b[?25l           Oculta o cursor
 *   \x1b[?25h           Reexibe o cursor
 */
bool render_init() {
    // Limpa | Reposiciona | Oculta
    if (printf("\x1b[2J\x1b[H\x1b[?25l") < 0) {
        return false;
    }
    if (fflush(stdout) != 0) {
        return false;
    }

    return true;
}

bool render_board(const Board* board, size_t gen_count) {
    if (board == nullptr) {
        LOG("Falha ao iniciar render_board");
        return false;
    }

    if (board->width == 0 || board->height == 0) {
        LOG("render_board: tamanhos invalidos");
        return false;
    }

    // Reposiciona
    if (printf("\x1b[Hgen count: %zu\n", gen_count) < 0) return false;

    for (size_t y = 0; y < board->height; y++) {
        for (size_t x = 0; x < board->width; x++) {
            uint8_t out_cell_local = 0;
            if (!read_board(board, x, y, &out_cell_local)) {
                return false;
            }
            if (out_cell_local == 0) {
                if (printf(".  ") < 0) return false;
            } else {
                if (printf("#  ") < 0) return false;
            }
        }
        if (printf("\n") < 0) {
            return false;
        }
    }

    if (fflush(stdout) != 0) {
        return false;
    }

    return true;
}

void render_destroy(void) {
    // Limopa | Reposiciona | Reexibe
    printf("\x1b[2J\x1b[H\x1b[?25h");
    fflush(stdout);
}