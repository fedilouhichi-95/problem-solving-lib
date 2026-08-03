#pragma once

/**
 * @file constants.hpp
 * @brief Common mathematical and competitive programming constants.
 */

#include <limits>

namespace psl {

/**
 * @brief Common default modulo for competitive programming (10^9 + 7).
 */
inline constexpr long long MOD = 1'000'000'007LL;

/**
 * @brief Alternative modulo commonly used (998,244,353).
 */
inline constexpr long long MOD2 = 998'244'353LL;

/**
 * @brief Infinity constant for 64-bit integers (LLONG_MAX / 2 to prevent overflow during addition).
 */
inline constexpr long long INF = std::numeric_limits<long long>::max() / 2;

/**
 * @brief Epsilon constant for floating-point comparisons.
 */
inline constexpr double EPS = 1e-9;

} // namespace psl
