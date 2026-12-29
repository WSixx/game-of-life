# Game of Life

Implementação simples do **Jogo da Vida de Conway** (*Conway's Game of Life*) em **C23**, executada diretamente no terminal com sequências ANSI.

![Demonstração do Game of Life](demo.gif)

## O que é o Game of Life?

Criado pelo matemático John Horton Conway em 1970, o Game of Life é um **autômato celular** sem jogadores: a evolução depende apenas do estado inicial do tabuleiro.

O universo é uma grade bidimensional onde cada célula pode estar **viva (`#`)** ou **morta (`.`)**. A cada geração, todas as células são atualizadas simultaneamente observando seus **8 vizinhos** (vizinhança de Moore) segundo quatro regras:

1. **Subpopulação:** célula viva com menos de 2 vizinhos vivos morre.
2. **Sobrevivência:** célula viva com 2 ou 3 vizinhos vivos continua viva.
3. **Superpopulação:** célula viva com mais de 3 vizinhos vivos morre.
4. **Reprodução:** célula morta com exatamente 3 vizinhos vivos nasce.

> Nesta implementação, o tabuleiro é **toroidal** (*wrap-around*): as bordas opostas se conectam, então padrões que saem de um lado reaparecem do outro.

## Padrões

No Game of Life, combinações iniciais de células geram comportamentos clássicos, como **vidas estáticas** (não mudam), **osciladores** (repetem ciclos no mesmo lugar), **naves** (*spaceships*, que se deslocam pela grade), **matusaléns** (padrões pequenos que evoluem por centenas ou milhares de gerações) e **canhões** (*guns*, que emitem naves periodicamente).

O projeto disponibiliza 18 padrões clássicos em `include/patterns.h` / `src/patterns.c`, aplicáveis com `set_pattern(board, pattern, origin_x, origin_y)`, além da função `fill_random_cells(board, density)` para inicialização aleatória com densidade entre `0` e `100`%.

### Vidas estáticas (*Still lifes*)

| Padrão | Enum | Tamanho |
| --- | --- | --- |
| Block | `PATTERN_BLOCK` | `2x2` |
| Beehive | `PATTERN_BEEHIVE` | `4x3` |
| Loaf | `PATTERN_LOAF` | `4x4` |
| Boat | `PATTERN_BOAT` | `3x3` |
| Tub | `PATTERN_TUB` | `3x3` |

**Block (`PATTERN_BLOCK`)**

```text
# #
# #
```

**Beehive (`PATTERN_BEEHIVE`)**

```text
. # # .
# . . #
. # # .
```

**Loaf (`PATTERN_LOAF`)**

```text
. # # .
# . . #
. # . #
. . # .
```

**Boat (`PATTERN_BOAT`)**

```text
# # .
# . #
. # .
```

**Tub (`PATTERN_TUB`)**

```text
. # .
# . #
. # .
```

### Osciladores (*Oscillators*)

| Padrão | Enum | Tamanho | Período |
| --- | --- | --- | --- |
| Blinker | `PATTERN_BLINKER` | `3x1` | 2 |
| Toad | `PATTERN_TOAD` | `4x2` | 2 |
| Beacon | `PATTERN_BEACON` | `4x4` | 2 |
| Pulsar | `PATTERN_PULSAR` | `13x13` | 3 |
| Pentadecathlon | `PATTERN_PENTADECATHLON` | `10x3` | 15 |

**Blinker (`PATTERN_BLINKER`)**

```text
# # #
```

**Toad (`PATTERN_TOAD`)**

```text
. # # #
# # # .
```

**Beacon (`PATTERN_BEACON`)**

```text
# # . .
# # . .
. . # #
. . # #
```

**Pulsar (`PATTERN_PULSAR`)**

```text
. . # # # . . . # # # . .
. . . . . . . . . . . . .
# . . . . # . # . . . . #
# . . . . # . # . . . . #
# . . . . # . # . . . . #
. . # # # . . . # # # . .
. . . . . . . . . . . . .
. . # # # . . . # # # . .
# . . . . # . # . . . . #
# . . . . # . # . . . . #
# . . . . # . # . . . . #
. . . . . . . . . . . . .
. . # # # . . . # # # . .
```

**Pentadecathlon (`PATTERN_PENTADECATHLON`)**

```text
. . # . . . . # . .
# # . # # # # . # #
. . # . . . . # . .
```

### Naves (*Spaceships*)

| Padrão | Enum | Tamanho | Período | Movimento |
| --- | --- | --- | --- | --- |
| Glider | `PATTERN_GLIDER` | `3x3` | 4 | Diagonal |
| Lightweight Spaceship (LWSS) | `PATTERN_LWSS` | `5x4` | 4 | Horizontal (direita) |
| Middleweight Spaceship (MWSS) | `PATTERN_MWSS` | `6x5` | 4 | Horizontal (direita) |
| Heavyweight Spaceship (HWSS) | `PATTERN_HWSS` | `7x5` | 4 | Horizontal (direita) |

**Glider (`PATTERN_GLIDER`)**

```text
. # .
. . #
# # #
```

**Lightweight Spaceship — LWSS (`PATTERN_LWSS`)**

```text
# . . # .
. . . . #
# . . . #
. # # # #
```

**Middleweight Spaceship — MWSS (`PATTERN_MWSS`)**

```text
. . # . . .
# . . . # .
. . . . . #
# . . . . #
. # # # # #
```

**Heavyweight Spaceship — HWSS (`PATTERN_HWSS`)**

```text
. . # # . . .
# . . . . # .
. . . . . . #
# . . . . . #
. # # # # # #
```

### Matusaléns (*Methuselahs*)

| Padrão | Enum | Tamanho | Comportamento |
| --- | --- | --- | --- |
| R-pentomino | `PATTERN_R_PENTOMINO` | `3x3` | Estabiliza na geração 1103 |
| Diehard | `PATTERN_DIEHARD` | `8x3` | Desaparece completamente na geração 130 |
| Acorn | `PATTERN_ACORN` | `7x3` | Estabiliza na geração 5206 |

**R-pentomino (`PATTERN_R_PENTOMINO`)**

```text
. # #
# # .
. # .
```

**Diehard (`PATTERN_DIEHARD`)**

```text
. . . . . . # .
# # . . . . . .
. # . . . # # #
```

**Acorn (`PATTERN_ACORN`)**

```text
. # . . . . .
. . . # . . .
# # . . # # #
```

### Canhões (*Guns*)

| Padrão | Enum | Tamanho | Comportamento |
| --- | --- | --- | --- |
| Gosper Glider Gun | `PATTERN_GOSPER_GLIDER_GUN` | `36x9` | Dispara um glider a cada 30 gerações |

**Gosper Glider Gun (`PATTERN_GOSPER_GLIDER_GUN`)**

```text
. . . . . . . . . . . . . . . . . . . . . . . . # . . . . . . . . . . .
. . . . . . . . . . . . . . . . . . . . . . # . # . . . . . . . . . . .
. . . . . . . . . . . . # # . . . . . . # # . . . . . . . . . . . . # #
. . . . . . . . . . . # . . . # . . . . # # . . . . . . . . . . . . # #
# # . . . . . . . . # . . . . . # . . . # # . . . . . . . . . . . . . .
# # . . . . . . . . # . . . # . # # . . . . # . # . . . . . . . . . . .
. . . . . . . . . . # . . . . . # . . . . . . . # . . . . . . . . . . .
. . . . . . . . . . . # . . . # . . . . . . . . . . . . . . . . . . . .
. . . . . . . . . . . . # # . . . . . . . . . . . . . . . . . . . . . .
```

> Dica: padrões maiores, como `PATTERN_GOSPER_GLIDER_GUN`, precisam de tabuleiros maiores (por exemplo, `45x25` ou mais) para evitar colisões rápidas pelo *wrap-around*.

## Estrutura do código atual

O projeto é dividido em módulos pequenos entre `include/` e `src/`:

```text
├── CMakeLists.txt
├── include/
│   ├── board.h         # Estrutura e operações do tabuleiro
│   ├── simulation.h    # Estado e avanço das gerações
│   ├── patterns.h      # Enum de padrões e funções de inicialização
│   ├── render.h        # Interface de renderização no terminal
│   └── log.h           # Macro simples de debug (LOG)
└── src/
    ├── board.c         # Grade 2D armazenada em array 1D (y * width + x)
    ├── simulation.c    # Vizinhança de Moore, regras e double buffering
    ├── patterns.c      # Offsets dos padrões clássicos, set_pattern e fill_random_cells
    ├── render.c        # Desenho no terminal usando códigos ANSI
    └── main.c          # Loop principal, intervalo de 200 ms e tratamento de Ctrl+C
```

### Principais detalhes de implementação

- **Tabuleiro (`board.c`):** usa um único vetor contíguo de `uint8_t` (`y * width + x`) e verifica *overflow* de multiplicação na alocação com `ckd_mul` (`<stdckdint.h>` do C23).
- **Simulação (`simulation.c`):** utiliza *double buffering* (`board` e `board_next`) para calcular a próxima geração sem interferir na leitura da geração atual, trocando os buffers ao final de `simulation_advance`.
- **Padrões (`patterns.c`):** cada padrão é definido por uma lista de deslocamentos (`dx`, `dy`) aplicados a partir de `(origin_x, origin_y)` com *wrap-around* via `set_pattern`; também oferece `fill_random_cells` para preencher o tabuleiro aleatoriamente conforme a densidade informada (`0` a `100`).
- **Renderização (`render.c`):** limpa a tela, oculta o cursor na inicialização (`render_init`), redesenha o tabuleiro reposicionando o cursor no topo a cada quadro (`render_board`) e restaura o terminal ao sair (`render_destroy`).
- **Execução (`main.c`):** cria uma grade `40x20`, inicializa células aleatórias com `45%` de densidade via `fill_random_cells` (com suporte a troca direta por `set_pattern`), atualiza a simulação a cada `200 ms` (`thrd_sleep`) e captura `SIGINT` (`Ctrl+C`) para encerrar limpando o terminal e liberando a memória.
- **Debug (`log.h`):** disponibiliza a macro `LOG(...)`, desativada por padrão (`DEBUG_ENABLED false`).

### Build e execução

```bash
cmake -B build
cmake --build build
./build/game
```

Pressione `Ctrl+C` para encerrar a simulação.
