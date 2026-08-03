#include <catch2/catch_test_macros.hpp>
#include <psl/math/number_theory.hpp>
#include <psl/math/combinatorics.hpp>
#include <vector>
#include <utility>

TEST_CASE("Number Theory functions", "[math][number_theory]") {
    REQUIRE(psl::gcd(12, 18) == 6);
    REQUIRE(psl::lcm(12, 18) == 36);

    REQUIRE(psl::modpow(2, 10, 1000) == 24);
    REQUIRE(psl::modpow(3, 4, 100) == 81);

    auto is_prime = psl::sieve_of_eratosthenes(10);
    REQUIRE(is_prime == std::vector<bool>{false, false, true, true, false, true, false, true, false, false, false});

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
