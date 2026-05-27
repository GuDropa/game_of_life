#pragma once

#include "grid.h"

#include <utility>
#include <vector>

namespace patterns {

using Pattern = std::vector<std::pair<int, int>>;

inline Pattern glider() {
    return {{1, 0}, {2, 1}, {0, 2}, {1, 2}, {2, 2}};
}

inline Pattern blinker() {
    return {{0, 0}, {1, 0}, {2, 0}};
}

inline Pattern toad() {
    return {{1, 0}, {2, 0}, {3, 0}, {0, 1}, {1, 1}, {2, 1}};
}

inline Pattern beacon() {
    return {{0, 0}, {1, 0}, {0, 1}, {3, 2}, {2, 3}, {3, 3}};
}

inline Pattern pulsar() {
    return {
        {2, 0}, {3, 0}, {4, 0}, {8, 0},  {9, 0},  {10, 0},
        {0, 2}, {5, 2}, {7, 2}, {12, 2},
        {0, 3}, {5, 3}, {7, 3}, {12, 3},
        {0, 4}, {5, 4}, {7, 4}, {12, 4},
        {2, 5}, {3, 5}, {4, 5}, {8, 5},  {9, 5},  {10, 5},
        {2, 7}, {3, 7}, {4, 7}, {8, 7},  {9, 7},  {10, 7},
        {0, 8}, {5, 8}, {7, 8}, {12, 8},
        {0, 9}, {5, 9}, {7, 9}, {12, 9},
        {0, 10},{5, 10},{7, 10},{12, 10},
        {2, 12},{3, 12},{4, 12},{8, 12}, {9, 12}, {10, 12},
    };
}

inline Pattern glider_gun() {
    return {
        {24, 0},
        {22, 1}, {24, 1},
        {12, 2}, {13, 2}, {20, 2}, {21, 2}, {34, 2}, {35, 2},
        {11, 3}, {15, 3}, {20, 3}, {21, 3}, {34, 3}, {35, 3},
        {0, 4},  {1, 4},  {10, 4}, {16, 4}, {20, 4}, {21, 4},
        {0, 5},  {1, 5},  {10, 5}, {14, 5}, {16, 5}, {17, 5}, {22, 5}, {24, 5},
        {10, 6}, {16, 6}, {24, 6},
        {11, 7}, {15, 7},
        {12, 8}, {13, 8},
    };
}

inline void place(Grid& grid, const Pattern& pattern, std::size_t ox, std::size_t oy) {
    for (auto [dx, dy] : pattern)
        grid.set(ox + dx, oy + dy, true);
}

}  // namespace patterns
