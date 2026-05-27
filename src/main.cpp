#include "config.h"
#include "grid.h"
#include "patterns.h"
#include "renderer.h"

#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>

#ifdef _WIN32
#include <conio.h>
#else
#include <fcntl.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace {

struct CliOptions {
    bool         parallel = config::ENABLE_PARALLEL_DEFAULT;
    std::size_t  threads  = config::DEFAULT_THREADS;
    std::size_t  width    = config::DEFAULT_WIDTH;
    std::size_t  height   = config::DEFAULT_HEIGHT;
    std::uint32_t seed    = config::DEFAULT_SEED;
    int          tick_ms  = config::DEFAULT_TICK_MS;
};

void print_usage(const char* prog) {
    std::cout << "Usage: " << prog
              << " [--parallel] [--threads N] [--rows R] [--cols C]"
              << " [--seed S] [--tick MS]\n";
}

bool parse_size(const char* s, std::size_t& out) {
    try { out = static_cast<std::size_t>(std::stoull(s)); return true; }
    catch (...) { return false; }
}

bool parse_uint32(const char* s, std::uint32_t& out) {
    try { out = static_cast<std::uint32_t>(std::stoul(s)); return true; }
    catch (...) { return false; }
}

bool parse_int(const char* s, int& out) {
    try { out = std::stoi(s); return true; }
    catch (...) { return false; }
}

CliOptions parse_args(int argc, char** argv) {
    CliOptions o;
    for (int i = 1; i < argc; ++i) {
        std::string a = argv[i];
        auto next = [&](const char* name) -> const char* {
            if (i + 1 >= argc) {
                std::cerr << "missing value for " << name << "\n";
                std::exit(2);
            }
            return argv[++i];
        };
        if (a == "--parallel")        o.parallel = true;
        else if (a == "--threads")    parse_size(next("--threads"), o.threads);
        else if (a == "--rows")       parse_size(next("--rows"),    o.height);
        else if (a == "--cols")       parse_size(next("--cols"),    o.width);
        else if (a == "--seed")       parse_uint32(next("--seed"),  o.seed);
        else if (a == "--tick")       parse_int(next("--tick"),     o.tick_ms);
        else if (a == "--help" || a == "-h") { print_usage(argv[0]); std::exit(0); }
        else { std::cerr << "unknown arg: " << a << "\n"; print_usage(argv[0]); std::exit(2); }
    }
    // V4 clamp threads.
    std::size_t hw = std::thread::hardware_concurrency();
    if (hw == 0) hw = 1;
    if (o.threads < 1) {
        std::cerr << "warn: threads<1, clamped to 1\n";
        o.threads = 1;
    }
    if (o.threads > hw) {
        std::cerr << "warn: threads>" << hw
                  << " (hardware_concurrency), clamped\n";
        o.threads = hw;
    }
    return o;
}

#ifndef _WIN32
bool kbhit() {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if (ch != EOF) {
        ungetc(ch, stdin);
        return true;
    }
    return false;
}

int getch() {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}
#else
bool kbhit_wrapper() { return _kbhit() != 0; }
int getch_wrapper() { return _getch(); }
#endif

bool key_pressed() {
#ifdef _WIN32
    return kbhit_wrapper();
#else
    return kbhit();
#endif
}

int read_key() {
#ifdef _WIN32
    return getch_wrapper();
#else
    return getch();
#endif
}

}  // namespace

int main(int argc, char** argv) {
    CliOptions opts = parse_args(argc, argv);

    Grid grid(opts.width, opts.height);
    Renderer renderer;

    bool paused = true;
    bool running = true;
    int delay_ms = opts.tick_ms;

    auto tick = [&]() {
        // V7 dispatch.
        if (opts.parallel) grid.step_parallel(opts.threads);
        else               grid.step();
    };

    auto status_line = [&]() {
        std::ostringstream s;
        s << "Mode: " << (opts.parallel ? "PARALLEL" : "SERIAL")
          << " | Threads: " << (opts.parallel ? opts.threads : std::size_t{1})
          << " | Grid: " << opts.width << "x" << opts.height
          << " | Tick: " << delay_ms << "ms"
          << " | " << (paused ? "PAUSED" : "RUNNING")
          << " | [Space]pause [Enter]step [R]rand [C]clr [1-4]patt [+/-]spd [Q]uit";
        return s.str();
    };

    renderer.clear_screen();

    patterns::place(grid, patterns::glider(), 2, 2);
    patterns::place(grid, patterns::pulsar(), 20, 8);

    renderer.render(grid, status_line());

    while (running) {
        if (key_pressed()) {
            int key = read_key();

            switch (key) {
                case 'q':
                case 'Q':
                case 27:
                    running = false;
                    break;

                case ' ':
                    paused = !paused;
                    if (!paused) {
                        renderer.clear_screen();
                        renderer.render(grid, status_line());
                    }
                    break;

                case '\r':
                case '\n':
                    if (paused) {
                        tick();
                        renderer.render(grid, status_line());
                    }
                    break;

                case 'r':
                case 'R':
                    grid.randomize_seeded(opts.seed, config::DEFAULT_DENSITY);
                    renderer.clear_screen();
                    renderer.render(grid, status_line());
                    break;

                case 'c':
                case 'C':
                    grid.clear();
                    renderer.clear_screen();
                    renderer.render(grid, status_line());
                    break;

                case '1':
                    patterns::place(grid, patterns::glider(),
                                    grid.width() / 2 - 1,
                                    grid.height() / 2 - 1);
                    renderer.render(grid, status_line());
                    break;

                case '2':
                    patterns::place(grid, patterns::blinker(),
                                    grid.width() / 2 - 1,
                                    grid.height() / 2);
                    renderer.render(grid, status_line());
                    break;

                case '3':
                    patterns::place(grid, patterns::pulsar(),
                                    grid.width() / 2 - 6,
                                    grid.height() / 2 - 6);
                    renderer.render(grid, status_line());
                    break;

                case '4':
                    grid.clear();
                    patterns::place(grid, patterns::glider_gun(), 1, 1);
                    renderer.clear_screen();
                    renderer.render(grid, status_line());
                    break;

                case '+':
                case '=':
                    delay_ms = std::max(config::MIN_DELAY_MS,
                                        delay_ms - config::DELAY_STEP_MS);
                    break;

                case '-':
                case '_':
                    delay_ms = std::min(config::MAX_DELAY_MS,
                                        delay_ms + config::DELAY_STEP_MS);
                    break;
            }
        }

        if (!paused) {
            tick();
            renderer.render(grid, status_line());
        }

        std::this_thread::sleep_for(std::chrono::milliseconds(delay_ms));
    }

    renderer.clear_screen();
    std::cout << "Game of Life terminated. Final generation: "
              << grid.generation() << "\n";
    return 0;
}
