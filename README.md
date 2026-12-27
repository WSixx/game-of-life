# Game of Life

Implementação simples do **Jogo da Vida de Conway** (*Conway's Game of Life*) em **C23**, executada diretamente no terminal com sequências ANSI.

## O que é o Game of Life?

Criado pelo matemático John Horton Conway em 1970, o Game of Life é um **autômato celular** sem jogadores: a evolução depende apenas do estado inicial do tabuleiro.

O universo é uma grade bidimensional onde cada célula pode estar **viva (`#`)** ou **morta (`.`)**. A cada geração, todas as células são atualizadas simultaneamente observando seus **8 vizinhos** (vizinhança de Moore) segundo quatro regras:

1. **Subpopulação:** célula viva com menos de 2 vizinhos vivos morre.
2. **Sobrevivência:** célula viva com 2 ou 3 vizinhos vivos continua viva.
3. **Superpopulação:** célula viva com mais de 3 vizinhos vivos morre.
4. **Reprodução:** célula morta com exatamente 3 vizinhos vivos nasce.

> Nesta implementação, o tabuleiro é **toroidal** (*wrap-around*): as bordas opostas se conectam, então padrões que saem de um lado reaparecem do outro.

## Padrões

No Game of Life, combinações iniciais de células geram comportamentos clássicos, como **vidas estáticas** (não mudam), **osciladores** (repetem ciclos no mesmo lugar) e **naves** (*spaceships*, que se deslocam pela grade).

Atualmente o projeto implementa dois padrões em `patterns.h` / `patterns.c`:

### Blinker (`PATTERN_BLINKER`)
Oscilador de período 2 que alterna entre uma linha horizontal e uma vertical:

```text
. . .      . # .
# # #  ->  . # .
. . .      . # .
```

### Glider (`PATTERN_GLIDER`)
Nave clássica de 5 células que se move na diagonal pelo tabuleiro a cada 4 gerações (padrão carregado atualmente no `main.c`):

```text
. # .
. . #
# # #
```

## Estrutura do código atual

O projeto é dividido em módulos pequenos entre `include/` e `src/`:

```text
├── CMakeLists.txt
├── include/
│   ├── board.h         # Estrutura e operações do tabuleiro
│   ├── simulation.h    # Estado e avanço das gerações
│   ├── patterns.h      # Definição dos padrões disponíveis
│   ├── render.h        # Interface de renderização no terminal
│   └── log.h           # Macro simples de debug (LOG)
└── src/
    ├── board.c         # Grade 2D armazenada em array 1D (y * width + x)
    ├── simulation.c    # Vizinhança de Moore, regras e double buffering
    ├── patterns.c      # Offsets do Blinker e do Glider + set_pattern
    ├── render.c        # Desenho no terminal usando códigos ANSI
    └── main.c          # Loop principal, intervalo de 200 ms e tratamento de Ctrl+C
```

### Principais detalhes de implementação

- **Tabuleiro (`board.c`):** usa um único vetor contíguo de `uint8_t` (`y * width + x`) e verifica *overflow* de multiplicação na alocação com `ckd_mul` (`<stdckdint.h>` do C23).
- **Simulação (`simulation.c`):** utiliza *double buffering* (`board` e `board_next`) para calcular a próxima geração sem interferir na leitura da geração atual, trocando os buffers ao final de `simulation_advance`.
- **Padrões (`patterns.c`):** cada padrão é definido por uma lista de deslocamentos (`dx`, `dy`) aplicados a partir de `(origin_x, origin_y)` com *wrap-around*.
- **Renderização (`render.c`):** limpa a tela, oculta o cursor na inicialização (`render_init`), redesenha o tabuleiro reposicionando o cursor no topo a cada quadro (`render_board`) e restaura o terminal ao sair (`render_destroy`).
- **Execução (`main.c`):** cria uma grade `15x15`, posiciona um `PATTERN_GLIDER` em `(0, 0)`, atualiza a simulação a cada `200 ms` (`thrd_sleep`) e captura `SIGINT` (`Ctrl+C`) para encerrar limpando o terminal e liberando a memória.
- **Debug (`log.h`):** disponibiliza a macro `LOG(...)`, desativada por padrão (`DEBUG_ENABLED false`).

### Build e execução

```bash
cmake -B build
cmake --build build
./build/game
```

Pressione `Ctrl+C` para encerrar a simulação.
