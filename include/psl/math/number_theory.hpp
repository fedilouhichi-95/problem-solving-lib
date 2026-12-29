#pragma once

/**
 * @file number_theory.hpp
 * @brief Number theory functions including GCD, LCM, fast modular exponentiation, prime sieve,
 * prime factorization, and modular inverse.
 */

#include <cstddef>
#include <numeric>
#include <psl/utils/constants.hpp>
#include <stdexcept>
#include <utility>
#include <vector>

namespace psl {

#if defined(__SIZEOF_INT128__) && !defined(PSL_NO_INT128)
__extension__ using psl_int128 = __int128;
#endif

/**
 * @brief Computes the greatest common divisor of two integers.
 * @tparam T Integer type.
 * @param a First integer.
 * @param b Second integer.
 * @return Greatest common divisor of a and b.
 * @complexity O(log min(a, b))
 */
template <typename T> [[nodiscard]] constexpr T gcd(T a, T b) noexcept {
    return std::gcd(a, b);
}

/**
 * @brief Computes the least common multiple of two integers.
 * @tparam T Integer type.
 * @param a First integer.
 * @param b Second integer.
 * @return Least common multiple of a and b.
 * @complexity O(log min(a, b))
 */
template <typename T> [[nodiscard]] constexpr T lcm(T a, T b) noexcept {
    return std::lcm(a, b);
}

/**
 * @brief Computes (a * b) % mod without overflow.
 * @param a First factor (any integer).
 * @param b Second factor (any integer).
 * @param mod Positive modulo value.
 * @return Residue of (a * b) modulo mod in [0, mod).
 * @throws std::invalid_argument If mod <= 0.
 * @note Uses the compiler's 128-bit extension when available (GCC/Clang) and
 *       falls back to binary doubling otherwise (MSVC). Define PSL_NO_INT128
 *       to force the portable fallback. The fallback is exact for any
 *       positive mod up to LLONG_MAX.
 * @complexity O(1) with 128-bit support, O(log mod) otherwise.
 */
[[nodiscard]] inline long long mul_mod(long long a, long long b, long long mod) {
    if (mod <= 0) {
        throw std::invalid_argument("mul_mod - Modulo must be positive");
    }
    a %= mod;
    if (a < 0)
        a += mod;
    b %= mod;
    if (b < 0)
        b += mod;
#if defined(__SIZEOF_INT128__) && !defined(PSL_NO_INT128)
    return static_cast<long long>((static_cast<psl_int128>(a) * b) % mod);
#else
    const unsigned long long um = static_cast<unsigned long long>(mod);
    unsigned long long ua = static_cast<unsigned long long>(a);
    unsigned long long ub = static_cast<unsigned long long>(b);
    unsigned long long res = 0;
    while (ub > 0) {
        if (ub & 1ULL) {
            res = (res + ua) % um;
        }
        ua = (ua * 2ULL) % um;
        ub >>= 1U;
    }
    return static_cast<long long>(res);
#endif
}

/**
 * @brief Computes (base^exp) % mod in logarithmic time.
 * @param base Base integer.
 * @param exp Non-negative exponent.
 * @param mod Modulo value (default MOD = 1,000,000,007).
 * @return (base^exp) % mod.
 * @throws std::invalid_argument If mod <= 0 or exp < 0.
 * @complexity O(log exp)
 */
[[nodiscard]] inline long long modpow(long long base, long long exp, long long mod = MOD) {
    if (mod <= 0) {
        throw std::invalid_argument("modpow - Modulo must be positive");
    }
    if (exp < 0) {
        throw std::invalid_argument("modpow - Exponent must be non-negative");
    }
    long long res = 1 % mod;
    base %= mod;
    if (base < 0)
        base += mod;

    while (exp > 0) {
        if (exp & 1) {
            res = mul_mod(res, base, mod);
        }
        base = mul_mod(base, base, mod);
        exp >>= 1;
    }
    return res;
}

/**
 * @brief Sieve of Eratosthenes to find all prime numbers up to n.
 * @param n Upper bound (inclusive).
 * @return Vector of booleans where is_prime[i] is true if i is prime, false otherwise.
 * @complexity O(n log log n)
 */
[[nodiscard]] inline std::vector<bool> sieve_of_eratosthenes(int n) {
    if (n < 0)
        return {};
    std::vector<bool> is_prime(static_cast<std::size_t>(n) + 1, true);
    is_prime[0] = false;
    if (n >= 1)
        is_prime[1] = false;

    for (int p = 2; p <= n / p; ++p) {
        if (is_prime[static_cast<std::size_t>(p)]) {
            for (int i = p * p; i <= n; i += p) {
                is_prime[static_cast<std::size_t>(i)] = false;
            }
        }
    }
    return is_prime;
}

/**
 * @brief Computes prime factorization of a positive integer n.
 * @param n Positive integer to factorize.
 * @return Vector of pairs (prime_factor, exponent).
 * @complexity O(sqrt(n))
 */
[[nodiscard]] inline std::vector<std::pair<long long, int>> prime_factorization(long long n) {
    std::vector<std::pair<long long, int>> factors;
    if (n <= 1)
        return factors;

    if (n % 2 == 0) {
        int count = 0;
        while (n % 2 == 0) {
            ++count;
            n /= 2;
        }
        factors.push_back({2, count});
    }
    for (long long d = 3; d <= n / d; d += 2) {
        if (n % d == 0) {
            int count = 0;
            while (n % d == 0) {
                ++count;
                n /= d;
            }
            factors.push_back({d, count});
        }
    }
    if (n > 1) {
        factors.push_back({n, 1});
    }
    return factors;
}

/**
 * @brief Computes modular multiplicative inverse of a modulo prime mod using Fermat's Little
 * Theorem.
 * @param a Number to invert.
 * @param mod Prime modulo (default MOD = 1,000,000,007).
 * @return Inverse of a modulo mod, i.e., (a^(mod-2)) % mod.
 * @throws std::invalid_argument If mod <= 1 or gcd(a, mod) != 1.
 * @complexity O(log mod)
 */
[[nodiscard]] inline long long mod_inverse(long long a, long long mod = MOD) {
    if (mod <= 1) {
        throw std::invalid_argument("mod_inverse - Modulo must be greater than 1");
    }
    if (std::gcd(a, mod) != 1) {
        throw std::invalid_argument("mod_inverse - Modular inverse does not exist");
    }
    return modpow(a, mod - 2, mod);
}

} // namespace psl
