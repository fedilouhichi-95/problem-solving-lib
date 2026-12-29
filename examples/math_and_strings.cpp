#include <psl/psl.hpp>
#include <iostream>
#include <string>
#include <vector>

int main() {
    psl::Combinatorics comb(20);
    std::cout << "C(10, 3) = " << comb.nCr(10, 3) << '\n';
    std::cout << "2^20 mod 1e9+7 = " << psl::modpow(2, 20, psl::MOD) << '\n';

    auto matches = psl::kmp_search("ababcabcabababd", "ababa");
    std::cout << "KMP matches:";
    for (int index : matches) {
        std::cout << ' ' << index;
    }
    std::cout << '\n';

    auto z = psl::z_function("aabcaabxaaaz");
    std::cout << "Z values:";
    for (std::size_t i = 0; i < z.size(); ++i) {
        std::cout << ' ' << z[i];
    }
    std::cout << '\n';

    auto factors = psl::prime_factorization(360);
    std::cout << "360 = 2^3 * 3^2 * 5^1" << '\n';
    return static_cast<int>(factors.size() == 3 ? 0 : 1);
}
