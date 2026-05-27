# SPEC — game_of_life

## §G goal
conway game of life. C++17. terminal render. opt-in multithread via feature flag. tunable constants for study (thread count, grid size, etc).

## §C constraints
- lang: C++17
- build: CMake >=3.16
- platform: windows primary (msvc), linux/macos best-effort
- threading: std::thread + std::mutex/atomic/barrier. no openmp. no external deps.
- feature flag: compile-time (cmake option) AND runtime (CLI arg or constant). default = serial.
- no heap thrash per gen: reuse buffers.
- toroidal grid (wraparound borders) — keep existing semantics.
- render: terminal only. no GUI.
- windows threading caveat: avoid WinAPI direct, use std lib. no detach.

## §I interfaces
- I.cli: `game_of_life [--parallel] [--threads N] [--rows R] [--cols C] [--seed S]`
- I.config: `include/config.h` — compile-time constants (see §V3)
- I.cmake_opt: `cmake -DGOL_PARALLEL=ON/OFF` toggles default build mode
- I.grid: `Grid` class — `step()`, `step_parallel(n)`, `at(r,c)`, `set(r,c,v)`, `rows()`, `cols()`
- I.patterns: `patterns.h` — glider/blinker/pulsar/glider_gun (existing)
- I.renderer: `Renderer` — terminal draw (existing)
- I.keys: existing controls (space/enter/r/c/1-4/+-/q) preserved

## §V invariants
- V1 serial step == parallel step. same seed, same N gens → identical grid. byte-equal.
- V2 feature flag off by default. `--parallel` absent ! serial path runs. no thread spawn.
- V3 config.h exposes: `DEFAULT_ROWS`, `DEFAULT_COLS`, `DEFAULT_THREADS`, `DEFAULT_TICK_MS`, `DEFAULT_SEED`, `ENABLE_PARALLEL_DEFAULT`. all `constexpr`.
- V4 thread count clamped: `1 <= threads <= hardware_concurrency()`. invalid ! clamp + warn.
- V5 no data race: step writes to back buffer only. read from front. swap after barrier.
- V6 row-partition: thread t owns rows `[t*R/N, (t+1)*R/N)`. no overlap. ghost reads use toroidal wrap.
- V7 no allocation inside step loop. buffers sized once at Grid ctor / resize.
- V8 all std::thread joined before step() returns. no detach.
- V9 toroidal wrap preserved in both paths (existing behavior).
- V10 cell rule: live with 2|3 neighbors survives. dead with 3 ! born. else dead.
- V11 windows build: no WinAPI threading. std::thread only. compiles clean on msvc /W4.
- V12 grid resize / pattern insert disabled mid-step. caller serializes.

## §T tasks
| id | st | desc | cites |
|----|----|------|-------|
| T1 | x | add `include/config.h` with constexpr params | V3 |
| T2 | x | add cmake option `GOL_PARALLEL` ! define `GOL_PARALLEL_BUILD` macro | I.cmake_opt,V2 |
| T3 | x | parse CLI args in `main.cpp` (`--parallel --threads --rows --cols --seed`) | I.cli,V4 |
| T4 | x | extend `Grid`: dual buffer (front/back). swap after step. | V5,V7 |
| T5 | x | impl `Grid::step()` serial using dual buffer | V5,V9,V10 |
| T6 | x | impl `Grid::step_parallel(n_threads)` row-partition + join | V5,V6,V8,V11 |
| T7 | x | dispatch in game loop: parallel flag ! step_parallel else step | V2 |
| T8 | x | clamp thread count, warn on invalid | V4 |
| T9 | x | equivalence test: 1000 gens serial vs parallel on seeded grid ! identical | V1 |
| T10 | x | bench harness: measure ms/gen serial vs parallel at sizes from config | V3 |
| T11 | x | update README: flag usage, constants, build options | I.cli,I.cmake_opt |

## §B bugs
| id | date | cause | fix |
|----|------|-------|-----|
