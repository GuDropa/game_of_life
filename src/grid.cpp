#include "grid.h"

#include <algorithm>
#include <random>
#include <thread>
#include <vector>

namespace {

inline int count_neighbors_at(const std::vector<char>& cells,
                              std::size_t width, std::size_t height,
                              std::size_t x, std::size_t y) {
    int count = 0;
    for (int dy = -1; dy <= 1; ++dy) {
        for (int dx = -1; dx <= 1; ++dx) {
            if (dx == 0 && dy == 0) continue;
            std::size_t nx = (x + static_cast<std::size_t>(dx + static_cast<int>(width))) % width;
            std::size_t ny = (y + static_cast<std::size_t>(dy + static_cast<int>(height))) % height;
            if (cells[ny * width + nx]) ++count;
        }
    }
    return count;
}

}  // namespace

Grid::Grid(std::size_t width, std::size_t height)
    : width_(width),
      height_(height),
      cells_(width * height, 0),
      buffer_(width * height, 0) {}

void Grid::set(std::size_t x, std::size_t y, bool alive) {
    if (x < width_ && y < height_)
        cells_[y * width_ + x] = alive ? 1 : 0;
}

bool Grid::get(std::size_t x, std::size_t y) const {
    if (x < width_ && y < height_)
        return cells_[y * width_ + x] != 0;
    return false;
}

void Grid::toggle(std::size_t x, std::size_t y) {
    if (x < width_ && y < height_)
        cells_[y * width_ + x] = cells_[y * width_ + x] ? 0 : 1;
}

void Grid::step_band(std::size_t y_begin, std::size_t y_end) {
    for (std::size_t y = y_begin; y < y_end; ++y) {
        for (std::size_t x = 0; x < width_; ++x) {
            int neighbors = count_neighbors_at(cells_, width_, height_, x, y);
            bool alive = cells_[y * width_ + x] != 0;
            // Conway: live with 2|3 survives; dead with 3 born.
            buffer_[y * width_ + x] =
                (alive ? (neighbors == 2 || neighbors == 3)
                       : (neighbors == 3))
                    ? 1 : 0;
        }
    }
}

void Grid::step() {
    step_band(0, height_);
    std::swap(cells_, buffer_);
    ++generation_;
}

void Grid::step_parallel(std::size_t n_threads) {
    // V4: clamp.
    std::size_t hw = std::thread::hardware_concurrency();
    if (hw == 0) hw = 1;
    if (n_threads < 1) n_threads = 1;
    if (n_threads > hw) n_threads = hw;
    if (n_threads > height_) n_threads = height_ ? height_ : 1;

    if (n_threads <= 1) {
        step();
        return;
    }

    // V6: row partition.
    std::vector<std::thread> workers;
    workers.reserve(n_threads - 1);

    std::size_t base = height_ / n_threads;
    std::size_t rem = height_ % n_threads;

    auto band_bounds = [&](std::size_t t) {
        std::size_t y_begin = t * base + std::min(t, rem);
        std::size_t y_end = y_begin + base + (t < rem ? 1 : 0);
        return std::make_pair(y_begin, y_end);
    };

    for (std::size_t t = 1; t < n_threads; ++t) {
        auto [yb, ye] = band_bounds(t);
        workers.emplace_back([this, yb, ye]() { step_band(yb, ye); });
    }
    // Main thread does band 0.
    {
        auto [yb, ye] = band_bounds(0);
        step_band(yb, ye);
    }
    // V8: join all.
    for (auto& w : workers) w.join();

    std::swap(cells_, buffer_);
    ++generation_;
}

void Grid::clear() {
    std::fill(cells_.begin(), cells_.end(), 0);
    generation_ = 0;
}

void Grid::randomize(double density) {
    std::random_device rd;
    randomize_seeded(rd(), density);
}

void Grid::randomize_seeded(std::uint32_t seed, double density) {
    std::mt19937 gen(seed);
    std::bernoulli_distribution dist(density);
    for (std::size_t i = 0; i < cells_.size(); ++i)
        cells_[i] = dist(gen) ? 1 : 0;
    generation_ = 0;
}

void Grid::for_each(
    std::function<void(std::size_t x, std::size_t y, bool alive)> fn) const {
    for (std::size_t y = 0; y < height_; ++y)
        for (std::size_t x = 0; x < width_; ++x)
            fn(x, y, cells_[y * width_ + x] != 0);
}

std::size_t Grid::population() const {
    std::size_t c = 0;
    for (char v : cells_) if (v) ++c;
    return c;
}

bool Grid::equals(const Grid& other) const {
    return width_ == other.width_ && height_ == other.height_ &&
           cells_ == other.cells_;
}
