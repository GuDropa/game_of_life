#pragma once

#include <cstddef>
#include <cstdint>

namespace config {

inline constexpr std::size_t DEFAULT_WIDTH        = 60;
inline constexpr std::size_t DEFAULT_HEIGHT       = 30;
inline constexpr std::size_t DEFAULT_THREADS      = 4;
inline constexpr int         DEFAULT_TICK_MS      = 100;
inline constexpr std::uint32_t DEFAULT_SEED       = 0xC0FFEEu;
inline constexpr double      DEFAULT_DENSITY      = 0.3;

#ifdef GOL_PARALLEL_BUILD
inline constexpr bool        ENABLE_PARALLEL_DEFAULT = true;
#else
inline constexpr bool        ENABLE_PARALLEL_DEFAULT = false;
#endif

inline constexpr int         MIN_DELAY_MS         = 20;
inline constexpr int         MAX_DELAY_MS         = 1000;
inline constexpr int         DELAY_STEP_MS        = 20;

inline constexpr std::size_t BENCH_GENERATIONS    = 1000;
inline constexpr std::size_t BENCH_WIDTH          = 512;
inline constexpr std::size_t BENCH_HEIGHT         = 512;

}  // namespace config
