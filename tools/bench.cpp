// Bench: ms/gen, serial vs parallel, at size from config::BENCH_*.
#include "config.h"
#include "grid.h"

#include <chrono>
#include <cstdio>
#include <thread>

namespace {

double run(Grid& g, std::size_t gens, bool parallel, std::size_t threads) {
    auto t0 = std::chrono::steady_clock::now();
    if (parallel) {
        for (std::size_t i = 0; i < gens; ++i) g.step_parallel(threads);
    } else {
        for (std::size_t i = 0; i < gens; ++i) g.step();
    }
    auto t1 = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(t1 - t0).count();
}

}  // namespace

int main() {
    const std::size_t W = config::BENCH_WIDTH;
    const std::size_t H = config::BENCH_HEIGHT;
    const std::size_t G = config::BENCH_GENERATIONS;
    const std::uint32_t SEED = config::DEFAULT_SEED;
    std::size_t hw = std::thread::hardware_concurrency();
    if (hw == 0) hw = 1;

    std::printf("bench grid=%zux%zu gens=%zu hw_threads=%zu\n", W, H, G, hw);
    std::printf("%-10s %-10s %-12s %-12s\n", "mode", "threads", "total_ms", "ms_per_gen");

    {
        Grid g(W, H);
        g.randomize_seeded(SEED);
        double ms = run(g, G, false, 1);
        std::printf("%-10s %-10zu %-12.2f %-12.4f\n",
                    "serial", std::size_t{1}, ms, ms / G);
    }

    for (std::size_t t : {std::size_t{2}, std::size_t{4}, hw}) {
        if (t == 0) continue;
        Grid g(W, H);
        g.randomize_seeded(SEED);
        double ms = run(g, G, true, t);
        std::printf("%-10s %-10zu %-12.2f %-12.4f\n",
                    "parallel", t, ms, ms / G);
    }
    return 0;
}
