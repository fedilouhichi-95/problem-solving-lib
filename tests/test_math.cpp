#include <catch2/catch_test_macros.hpp>
#include <climits>
#include <psl/math/combinatorics.hpp>
#include <psl/math/number_theory.hpp>
#include <stdexcept>
#include <utility>
#include <vector>

TEST_CASE("Number Theory functions", "[math][number_theory]") {
    REQUIRE(psl::gcd(12, 18) == 6);
    REQUIRE(psl::lcm(12, 18) == 36);

    REQUIRE(psl::modpow(2, 10, 1000) == 24);
    REQUIRE(psl::modpow(3, 4, 100) == 81);

    auto is_prime = psl::sieve_of_eratosthenes(10);
    REQUIRE(is_prime == std::vector<bool>{false, false, true, true, false, true, false, true, false,
                                          false, false});

    auto factors = psl::prime_factorization(60); // 2^2 * 3^1 * 5^1
    REQUIRE(factors.size() == 3);
    REQUIRE(factors[0] == std::make_pair(2LL, 2));
    REQUIRE(factors[1] == std::make_pair(3LL, 1));
    REQUIRE(factors[2] == std::make_pair(5LL, 1));

    long long inv = psl::mod_inverse(3, 7); // 3 * 5 = 15 = 1 mod 7
    REQUIRE(inv == 5);
}

TEST_CASE("Combinatorics nCr and nPr", "[math][combinatorics]") {
    psl::Combinatorics comb(10, 1'000'000'007LL);

    REQUIRE(comb.nCr(5, 2) == 10);
    REQUIRE(comb.nCr(5, 0) == 1);
    REQUIRE(comb.nCr(5, 5) == 1);
    REQUIRE(comb.nCr(5, 6) == 0);

    REQUIRE(comb.nPr(5, 2) == 20);
    REQUIRE(comb.fact(5) == 120);
}

TEST_CASE("Combinatorics validates arguments before allocation", "[math][combinatorics]") {
    REQUIRE_THROWS_AS(psl::Combinatorics(-1), std::invalid_argument);
    REQUIRE_THROWS_AS(psl::Combinatorics(-2), std::invalid_argument);
    REQUIRE_THROWS_AS(psl::Combinatorics(5, 0), std::invalid_argument);
    REQUIRE_THROWS_AS(psl::Combinatorics(5, -7), std::invalid_argument);
    REQUIRE_THROWS_AS(psl::Combinatorics(7, 7), std::invalid_argument);

    psl::Combinatorics zero(0);
    REQUIRE(zero.fact(0) == 1);
    REQUIRE(zero.nCr(0, 0) == 1);

    psl::Combinatorics small(3, 7);
    REQUIRE(small.nCr(3, 2) == 3);
    REQUIRE(small.nPr(3, 2) == 6);
    REQUIRE_THROWS_AS(small.fact(4), std::out_of_range);
    REQUIRE_THROWS_AS(small.invFact(-1), std::out_of_range);
    REQUIRE(small.nCr(4, 2) == 0);
    REQUIRE(small.nCr(2, -1) == 0);
}

TEST_CASE("Modular arithmetic validates inputs and normalizes results", "[math][number_theory]") {
    REQUIRE(psl::mul_mod(3, 4, 7) == 5);
    REQUIRE(psl::mul_mod(-3, 4, 7) == 2);
    REQUIRE(psl::mul_mod(3, -4, 7) == 2);
    REQUIRE(psl::mul_mod(LLONG_MAX - 1, LLONG_MAX - 1, LLONG_MAX) == 1);
    REQUIRE_THROWS_AS(psl::mul_mod(1, 1, 0), std::invalid_argument);
    REQUIRE_THROWS_AS(psl::mul_mod(1, 1, -7), std::invalid_argument);

    REQUIRE(psl::modpow(-2, 3, 5) == 2);
    REQUIRE(psl::modpow(2, 0, 1) == 0);
    REQUIRE(psl::modpow(2, 10, 1000) == 24);
    REQUIRE_THROWS_AS(psl::modpow(2, -1, 7), std::invalid_argument);
    REQUIRE_THROWS_AS(psl::modpow(2, 10, 0), std::invalid_argument);

    REQUIRE(psl::mod_inverse(3, 7) == 5);
    REQUIRE_THROWS_AS(psl::mod_inverse(0, 7), std::invalid_argument);
    REQUIRE_THROWS_AS(psl::mod_inverse(4, 6), std::invalid_argument);
    REQUIRE_THROWS_AS(psl::mod_inverse(3, 0), std::invalid_argument);
}

TEST_CASE("Sieve and factorization edge cases", "[math][number_theory]") {
    REQUIRE(psl::sieve_of_eratosthenes(-1).empty());
    REQUIRE(psl::sieve_of_eratosthenes(0) == std::vector<bool>{false});
    REQUIRE(psl::sieve_of_eratosthenes(1) == std::vector<bool>{false, false});
    REQUIRE(psl::sieve_of_eratosthenes(2) == std::vector<bool>{false, false, true});

    auto primes_100 = psl::sieve_of_eratosthenes(100);
    long long count = 0;
    for (bool prime : primes_100) {
        if (prime)
            ++count;
    }
    REQUIRE(count == 25);

    REQUIRE(psl::prime_factorization(0).empty());
    REQUIRE(psl::prime_factorization(1).empty());
    REQUIRE(psl::prime_factorization(-12).empty());
    REQUIRE(psl::prime_factorization(97) == std::vector<std::pair<long long, int>>{{97, 1}});
    REQUIRE(psl::prime_factorization(360) ==
            std::vector<std::pair<long long, int>>{{2, 3}, {3, 2}, {5, 1}});
    REQUIRE(psl::prime_factorization(1LL << 40) == std::vector<std::pair<long long, int>>{{2, 40}});
    REQUIRE(psl::prime_factorization(1'000'000'007LL) ==
            std::vector<std::pair<long long, int>>{{1'000'000'007LL, 1}});
}
