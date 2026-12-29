#pragma once

/**
 * @file types.hpp
 * @brief Common competitive programming type aliases and shortcuts.
 */

#include <cstdint>
#include <utility>
#include <vector>

namespace psl {

/// Shortcut for long long (64-bit signed integer)
using ll = long long;

/// Shortcut for unsigned long long (64-bit unsigned integer)
using ull = unsigned long long;

/// Shortcut for pair of ints
using pii = std::pair<int, int>;

/// Shortcut for pair of 64-bit integers
using pll = std::pair<ll, ll>;

/// Shortcut for 1D vector of ints
using vi = std::vector<int>;

/// Shortcut for 1D vector of 64-bit integers
using vll = std::vector<ll>;

/// Shortcut for 2D vector of ints
using vvi = std::vector<vi>;

/// Shortcut for 2D vector of 64-bit integers
using vvll = std::vector<vll>;

} // namespace psl
