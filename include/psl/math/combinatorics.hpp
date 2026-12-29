#pragma once

/**
 * @file combinatorics.hpp
 * @brief Precomputed factorials and modular inverses for combinations (nCr) and permutations (nPr).
 */

#include <psl/utils/constants.hpp>
#include <psl/math/number_theory.hpp>
#include <vector>
#include <cstddef>
#include <stdexcept>

namespace psl {

/**
 * @class Combinatorics
 * @brief Precalculates factorials and inverse factorials up to max_n modulo a prime for O(1) nCr and nPr queries.
 */
class Combinatorics {
public:
    /**
     * @brief Constructs Combinatorics precalculation tables up to max_n.
     * @param max_n Maximum value of n for queries.
     * @param mod Prime modulo (default MOD = 1,000,000,007).
     * @throws std::invalid_argument If max_n < 0, mod <= 0, or max_n >= mod.
     * @complexity O(N + log mod)
     */
    explicit Combinatorics(int max_n, long long mod = MOD)
        : max_n_(max_n), mod_(mod) {
        if (max_n < 0) {
            throw std::invalid_argument("Combinatorics - max_n must be non-negative");
        }
        if (mod <= 0) {
            throw std::invalid_argument("Combinatorics - Modulo must be positive");
        }
        if (static_cast<long long>(max_n) >= mod) {
            throw std::invalid_argument("Combinatorics - max_n must be less than mod");
        }
        fact_.resize(static_cast<std::size_t>(max_n) + 1);
        inv_fact_.resize(static_cast<std::size_t>(max_n) + 1);
        fact_[0] = 1 % mod_;
        for (int i = 1; i <= max_n; ++i) {
            fact_[i] = mul_mod(fact_[i - 1], i, mod_);
        }
        inv_fact_[max_n] = mod_inverse(fact_[max_n], mod_);
        for (int i = max_n - 1; i >= 0; --i) {
            inv_fact_[i] = mul_mod(inv_fact_[i + 1], i + 1, mod_);
        }
    }

    /**
     * @brief Computes nCr % mod (n choose r).
     * @param n Total items count.
     * @param r Chosen items count.
     * @return Combination value nCr modulo mod, or 0 if r < 0 or r > n.
     * @complexity O(1)
     */
    [[nodiscard]] long long nCr(int n, int r) const {
        if (r < 0 || r > n || n > max_n_) {
            return 0;
        }
        long long num = fact_[n];
        long long den = mul_mod(inv_fact_[r], inv_fact_[n - r], mod_);
        return mul_mod(num, den, mod_);
    }

    /**
     * @brief Computes nPr % mod (n permutations of r).
     * @param n Total items count.
     * @param r Chosen items count.
     * @return Permutation value nPr modulo mod, or 0 if r < 0 or r > n.
     * @complexity O(1)
     */
    [[nodiscard]] long long nPr(int n, int r) const {
        if (r < 0 || r > n || n > max_n_) {
            return 0;
        }
        return mul_mod(fact_[n], inv_fact_[n - r], mod_);
    }

    /**
     * @brief Returns n! % mod.
     * @param n Factorial index.
     * @return n! % mod.
     * @throws std::out_of_range If n < 0 or n > max_n.
     * @complexity O(1)
     */
    [[nodiscard]] long long fact(int n) const {
        if (n < 0 || n > max_n_) {
            throw std::out_of_range("Combinatorics::fact - Index out of range");
        }
        return fact_[n];
    }

    /**
     * @brief Returns (n!)^(-1) % mod.
     * @param n Index.
     * @return Inverse factorial (n!)^(-1) % mod.
     * @throws std::out_of_range If n < 0 or n > max_n.
     * @complexity O(1)
     */
    [[nodiscard]] long long invFact(int n) const {
        if (n < 0 || n > max_n_) {
            throw std::out_of_range("Combinatorics::invFact - Index out of range");
        }
        return inv_fact_[n];
    }

private:
    int max_n_;
    long long mod_;
    std::vector<long long> fact_;
    std::vector<long long> inv_fact_;
};

} // namespace psl
