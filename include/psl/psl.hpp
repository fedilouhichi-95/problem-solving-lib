#pragma once

/**
 * @file psl.hpp
 * @brief Master header for the Problem Solving Library (psl).
 *
 * Including this single header grants access to all psl modules:
 * - Utilities (type shortcuts, constants, fast I/O, debugging)
 * - Data Structures (UnionFind, SegmentTree, FenwickTree, SparseTable)
 * - Graph Algorithms (BFS, DFS, Dijkstra, Kruskal MST, Topological Sort, LCA,
 *   Bellman-Ford, Floyd-Warshall, Dinic max-flow)
 * - Math & Number Theory (GCD/LCM, ModPow, Sieve, Prime Factorization, ModInverse, Combinatorics)
 * - String Algorithms (KMP, Z-Function, Suffix Array/LCP, Suffix Automaton)
 * - Geometry (Point, cross/dot, convex hull, polygon area)
 *
 * @namespace psl
 * @brief Problem Solving Library: header-only algorithms and data structures.
 */

// ============================================================================
// 1. UTILITIES
// ============================================================================
#include <psl/utils/constants.hpp>
#include <psl/utils/debug.hpp>
#include <psl/utils/io.hpp>
#include <psl/utils/types.hpp>

// ============================================================================
// 2. DATA STRUCTURES
// ============================================================================
#include <psl/data_structures/fenwick_tree.hpp>
#include <psl/data_structures/segment_tree.hpp>
#include <psl/data_structures/sparse_table.hpp>
#include <psl/data_structures/union_find.hpp>

// ============================================================================
// 3. GRAPH ALGORITHMS
// ============================================================================
#include <psl/graph/bellman_ford.hpp>
#include <psl/graph/bfs_dfs.hpp>
#include <psl/graph/dijkstra.hpp>
#include <psl/graph/dinic.hpp>
#include <psl/graph/floyd_warshall.hpp>
#include <psl/graph/lca.hpp>
#include <psl/graph/mst.hpp>
#include <psl/graph/topo_sort.hpp>

// ============================================================================
// 4. MATHEMATICS & NUMBER THEORY
// ============================================================================
#include <psl/math/combinatorics.hpp>
#include <psl/math/number_theory.hpp>

// ============================================================================
// 5. STRING ALGORITHMS
// ============================================================================
#include <psl/string/kmp.hpp>
#include <psl/string/suffix_array.hpp>
#include <psl/string/suffix_automaton.hpp>
#include <psl/string/z_function.hpp>

// ============================================================================
// 6. GEOMETRY
// ============================================================================
#include <psl/geometry/geometry.hpp>
