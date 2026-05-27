#include "renderer.h"

#include <iostream>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#else
#include <cstdlib>
#endif

Renderer::Renderer() {
#ifdef _WIN32
    // Enable virtual terminal processing for ANSI escape codes on Windows
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    GetConsoleMode(hOut, &mode);
    SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
}

void Renderer::move_cursor_home() const {
    std::cout << "\033[H";
}

void Renderer::clear_screen() const {
#ifdef _WIN32
    std::cout << "\033[2J\033[H";
#else
    std::cout << "\033[2J\033[H";
#endif
}

void Renderer::render(const Grid& grid, const std::string& status) const {
    // Home + erase-to-end-of-screen: redraws in place, wipes any stale text
    // below (status line, old help, etc) so the matrix stays "parada".
    std::ostringstream oss;
    oss << "\033[H";

    std::string border(grid.width(), '-');
    oss << '+' << border << "+\n";

    for (std::size_t y = 0; y < grid.height(); ++y) {
        oss << '|';
        for (std::size_t x = 0; x < grid.width(); ++x) {
            oss << (grid.get(x, y) ? ALIVE_CHAR : DEAD_CHAR);
        }
        oss << "|\n";
    }

    oss << '+' << border << "+\n";
    oss << " Gen: " << grid.generation()
        << " | Pop: " << grid.population() << "\n";
    if (!status.empty()) oss << ' ' << status << '\n';

    oss << "\033[0J";  // erase from cursor to end of screen.
    std::cout << oss.str() << std::flush;
}

void Renderer::show_help() const {
    std::cout << "\n"
              << " Conway's Game of Life - Controls:\n"
              << " ----------------------------------\n"
              << "  [Space] Pause/Resume\n"
              << "  [Enter] Step (when paused)\n"
              << "  [R]     Randomize grid\n"
              << "  [C]     Clear grid\n"
              << "  [1]     Place Glider\n"
              << "  [2]     Place Blinker\n"
              << "  [3]     Place Pulsar\n"
              << "  [4]     Place Glider Gun\n"
              << "  [+/-]   Speed up / slow down\n"
              << "  [Q/Esc] Quit\n"
              << " ----------------------------------\n"
              << std::endl;
}
