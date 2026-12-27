#ifndef RENDER_H
#define RENDER_H

#include <stddef.h>

#include "board.h"

[[nodiscard]] bool render_init(void);
[[nodiscard]] bool render_board(const Board* board, size_t gen_count);
void render_destroy(void);

#endif