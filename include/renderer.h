#pragma once

#include "grid.h"

#include <string>


class Renderer {
public:
    Renderer();

    void render(const Grid& grid, const std::string& status = {}) const;
    void clear_screen() const;
    void show_help() const;

private:
    void move_cursor_home() const;

    static constexpr char ALIVE_CHAR = '#';
    static constexpr char DEAD_CHAR = '.';
};
