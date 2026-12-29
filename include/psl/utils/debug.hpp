#pragma once

/**
 * @file debug.hpp
 * @brief Debug macro PSL_DEBUG(x) active when PSL_LOCAL is defined.
 */

#include <iostream>
#include <psl/utils/io.hpp>

/**
 * @def PSL_DEBUG
 * @brief Prints `value` and its source line to `stderr` when `PSL_LOCAL` is defined;
 *        expands to a no-op otherwise.
 * @param x Expression to inspect.
 * @complexity O(1) when disabled, O(cost of streaming x) when enabled.
 */
#ifdef PSL_LOCAL
#define PSL_DEBUG(x)                                                                               \
    std::cerr << "[DEBUG] " << #x << " = " << (x) << " (Line " << __LINE__ << ")" << std::endl
#else
#define PSL_DEBUG(x) ((void)0)
#endif
