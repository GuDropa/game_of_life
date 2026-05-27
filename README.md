# Conway's Game of Life

Implementacao do Jogo da Vida de Conway em C++17 com renderizacao no terminal.
Suporte opcional a processamento paralelo via `std::thread`.

## Regras

1. Celula viva com menos de 2 vizinhos vivos morre (subpopulacao)
2. Celula viva com 2 ou 3 vizinhos vivos sobrevive
3. Celula viva com mais de 3 vizinhos vivos morre (superpopulacao)
4. Celula morta com exatamente 3 vizinhos vivos se torna viva (reproducao)

O grid usa bordas toroidais (wraparound).

## Build

```bash
cmake -B build                      # serial por padrao
cmake -B build -DGOL_PARALLEL=ON    # paralelo habilitado por padrao
cmake --build build
```

Opcoes CMake:

| Opcao              | Padrao | Efeito                                            |
|--------------------|--------|---------------------------------------------------|
| `GOL_PARALLEL`     | OFF    | Define `ENABLE_PARALLEL_DEFAULT=true` em `config.h` |
| `GOL_BUILD_TESTS`  | ON     | Compila `test_equivalence`                        |
| `GOL_BUILD_BENCH`  | ON     | Compila `bench`                                   |

## Executar

```bash
./build/game_of_life                                    # default
./build/game_of_life --parallel --threads 8             # forca paralelo
./build/game_of_life --rows 100 --cols 200 --seed 0x42
```

Argumentos:

| Arg           | Padrao (`config.h`)    | Descricao                              |
|---------------|------------------------|----------------------------------------|
| `--parallel`  | `ENABLE_PARALLEL_DEFAULT` | Ativa `step_parallel`                  |
| `--threads N` | `DEFAULT_THREADS`      | Threads (clamp `[1, hardware_concurrency()]`) |
| `--rows R`    | `DEFAULT_HEIGHT`       | Altura do grid                         |
| `--cols C`    | `DEFAULT_WIDTH`        | Largura do grid                        |
| `--seed S`    | `DEFAULT_SEED`         | Seed para randomize (`R`)              |
| `--tick MS`   | `DEFAULT_TICK_MS`      | Delay entre geracoes                   |

## Constantes de estudo (`include/config.h`)

Edite `include/config.h` para ajustar parametros de experimento sem CLI:

```cpp
inline constexpr std::size_t DEFAULT_THREADS   = 4;
inline constexpr std::size_t BENCH_WIDTH       = 512;
inline constexpr std::size_t BENCH_HEIGHT      = 512;
inline constexpr std::size_t BENCH_GENERATIONS = 1000;
```

## Verificacao

Equivalencia serial vs paralelo (1000 geracoes, byte-equal):

```bash
ctest --test-dir build --output-on-failure
# ou:
./build/test_equivalence
```

Benchmark:

```bash
./build/bench
```

## Multithreading no Windows

Usa apenas `std::thread` / `<thread>` / `<mutex>` da stdlib — nada de WinAPI
direto. CMake usa `find_package(Threads)` que resolve para a runtime correta
no MSVC. Compila limpo em `/W4`.

Modelo: dual buffer (front lido, back escrito) + particao por linhas. Cada
thread possui uma faixa contigua `[t*H/N, (t+1)*H/N)`. Sem mutex no hot path,
join no fim do step, swap dos buffers.

## Controles

| Tecla       | Acao                       |
|-------------|----------------------------|
| `Espaco`    | Pausar / Continuar         |
| `Enter`     | Avancar 1 geracao (paused) |
| `R`         | Randomizar grid (seed)     |
| `C`         | Limpar grid                |
| `1`         | Inserir Glider             |
| `2`         | Inserir Blinker            |
| `3`         | Inserir Pulsar             |
| `4`         | Inserir Glider Gun         |
| `+` / `-`   | Aumentar / Diminuir velocidade |
| `Q` / `Esc` | Sair                       |

## Estrutura

```
game_of_life/
├── CMakeLists.txt
├── SPEC.md             # especificacao (caveman)
├── README.md
├── include/
│   ├── config.h        # constantes de estudo + feature flag default
│   ├── grid.h          # Grid: step() e step_parallel()
│   ├── patterns.h      # Padroes classicos
│   └── renderer.h      # Renderizacao no terminal
├── src/
│   ├── grid.cpp
│   ├── renderer.cpp
│   └── main.cpp        # CLI parse + game loop
├── tests/
│   └── test_equivalence.cpp  # V1: serial == paralelo
└── tools/
    └── bench.cpp             # serial vs paralelo, ms/gen
```
