#pragma once

/**
 * @file psl.hpp
 * @brief Master header for the Problem Solving Library (psl).
 *
 * Including this single header grants access to all psl modules:
 * - Utilities (type shortcuts, constants, fast I/O, debugging)
 * - Data Structures (UnionFind, SegmentTree, FenwickTree, SparseTable)
 * - Graph Algorithms (BFS, DFS, Dijkstra, Kruskal MST, Topological Sort)
 * - Math & Number Theory (GCD/LCM, ModPow, Sieve, Prime Factorization, ModInverse, Combinatorics)
 * - String Algorithms (KMP, Z-Function)
 */

// ============================================================================
// 1. UTILITIES
// ============================================================================
#include <psl/utils/types.hpp>
#include <psl/utils/constants.hpp>
#include <psl/utils/io.hpp>
#include <psl/utils/debug.hpp>

// ============================================================================
// 2. DATA STRUCTURES
// ============================================================================
#include <psl/data_structures/union_find.hpp>
#include <psl/data_structures/segment_tree.hpp>
#include <psl/data_structures/fenwick_tree.hpp>
#include <psl/data_structures/sparse_table.hpp>

// ============================================================================
// 3. GRAPH ALGORITHMS
// ============================================================================
#include <psl/graph/bfs_dfs.hpp>
#include <psl/graph/dijkstra.hpp>
#include <psl/graph/mst.hpp>
#include <psl/graph/topo_sort.hpp>

// ============================================================================
// 4. MATHEMATICS & NUMBER THEORY
// ============================================================================
#include <psl/math/number_theory.hpp>
#include <psl/math/combinatorics.hpp>

// ============================================================================
// 5. STRING ALGORITHMS
// ============================================================================
#include <psl/string/kmp.hpp>
#include <psl/string/z_function.hpp>

namespace psl {

// Core namespace for Problem Solving Library (psl)

} // namespace psl
