#pragma once

/**
 * @file debug.hpp
 * @brief Debug macro PSL_DEBUG(x) active when PSL_LOCAL is defined.
 */

#include <iostream>
#include <psl/utils/io.hpp>

#ifdef PSL_LOCAL
#define PSL_DEBUG(x)                                                                               \
    std::cerr << "[DEBUG] " << #x << " = " << (x) << " (Line " << __LINE__ << ")" << std::endl
#else
#define PSL_DEBUG(x) ((void)0)
#endif
