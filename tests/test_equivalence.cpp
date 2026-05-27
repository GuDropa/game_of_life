// V1: serial step == parallel step. Same seed, same N gens -> byte-equal.
#include "config.h"
#include "grid.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <thread>

namespace {

bool run_case(std::size_t w, std::size_t h, std::uint32_t seed,
              std::size_t generations, std::size_t threads) {
    Grid a(w, h);
    Grid b(w, h);
    a.randomize_seeded(seed, config::DEFAULT_DENSITY);
    b.randomize_seeded(seed, config::DEFAULT_DENSITY);

    if (!a.equals(b)) {
        std::fprintf(stderr, "FAIL: initial seeded grids differ\n");
        return false;
    }

    for (std::size_t g = 0; g < generations; ++g) {
        a.step();
        b.step_parallel(threads);
        if (!a.equals(b)) {
            std::fprintf(stderr,
                         "FAIL: divergence at gen=%zu (w=%zu h=%zu seed=0x%X "
                         "threads=%zu)\n",
                         g + 1, w, h, seed, threads);
            return false;
        }
    }
    return true;
}

}  // namespace

int main() {
    std::size_t hw = std::thread::hardware_concurrency();
    if (hw == 0) hw = 1;

    struct Case {
        std::size_t w, h, gens, threads;
        std::uint32_t seed;
    };

    // Cover: rectangular, square, threads > height, odd remainder, large.
    Case cases[] = {
        { 30, 20, 200, 2,        0xC0FFEEu },
        { 64, 64, 1000, 4,       0xDEADBEEFu },
        { 13, 7,  300, hw,       0x12345u },
        { 100, 50, 500, hw,      0xABCDEFu },
        { 7, 200, 250, 3,        0x999u },
    };

    int failed = 0;
    for (auto c : cases) {
        std::size_t t = c.threads == 0 ? 1 : c.threads;
        std::printf("case w=%zu h=%zu gens=%zu threads=%zu seed=0x%X ... ",
                    c.w, c.h, c.gens, t, c.seed);
        std::fflush(stdout);
        if (run_case(c.w, c.h, c.seed, c.gens, t)) {
            std::printf("OK\n");
        } else {
            std::printf("FAIL\n");
            ++failed;
        }
    }

    if (failed) {
        std::fprintf(stderr, "%d case(s) failed\n", failed);
        return 1;
    }
    std::printf("all equivalence cases OK\n");
    return 0;
}
