#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <vector>

class Grid {
public:
    Grid(std::size_t width, std::size_t height);

    void set(std::size_t x, std::size_t y, bool alive);
    bool get(std::size_t x, std::size_t y) const;
    void toggle(std::size_t x, std::size_t y);

    // V5: dual buffer; reads front, writes back, swaps at end.
    void step();
    // V6/V8: row-partition with std::thread; joins before return.
    // n_threads is clamped to [1, hardware_concurrency()] (V4).
    void step_parallel(std::size_t n_threads);

    void clear();
    void randomize(double density = 0.3);
    // Deterministic randomize for reproducibility (V1 equivalence test).
    void randomize_seeded(std::uint32_t seed, double density = 0.3);

    void for_each(std::function<void(std::size_t x, std::size_t y, bool alive)> fn) const;

    std::size_t width() const { return width_; }
    std::size_t height() const { return height_; }
    std::size_t generation() const { return generation_; }
    std::size_t population() const;

    // For tests: compare raw cell state.
    bool equals(const Grid& other) const;

private:
    // Compute the next state of the row band [y_begin, y_end) into back buffer.
    void step_band(std::size_t y_begin, std::size_t y_end);

    std::size_t width_;
    std::size_t height_;
    std::size_t generation_ = 0;
    // Using std::vector<char> instead of vector<bool> for thread-safe
    // independent element writes (vector<bool> packs bits and is unsafe
    // for concurrent writes to neighbouring elements).
    std::vector<char> cells_;
    std::vector<char> buffer_;
};
