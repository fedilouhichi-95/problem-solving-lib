#include <chrono>
#include <cstdint>
#include <iostream>
#include <psl/psl.hpp>
#include <string>
#include <vector>

namespace {

using Clock = std::chrono::steady_clock;

volatile long long bench_sink = 0;

template <typename Fn>
void run_benchmark(const std::string& name, const std::string& size, Fn&& fn) {
    const auto start = Clock::now();
    fn();
    const auto elapsed =
        std::chrono::duration_cast<std::chrono::microseconds>(Clock::now() - start).count();
    std::cout << name << " | " << size << " | " << (static_cast<double>(elapsed) / 1000.0)
              << " ms\n";
}

} // namespace

int main() {
    run_benchmark("SegmentTree::query", "n=1e6, q=1e5", [] {
        const int n = 1'000'000;
        std::vector<long long> data(static_cast<std::size_t>(n), 1);
        psl::SegmentTree<long long> st(data, 0);
        std::uint64_t state = 123456789ULL;
        long long total = 0;
        for (int q = 0; q < 100'000; ++q) {
            state = state * 6364136223846793005ULL + 1442695040888963407ULL;
            const int l = static_cast<int>(state % static_cast<std::uint64_t>(n));
            state = state * 6364136223846793005ULL + 1442695040888963407ULL;
            const int r = l + 1 + static_cast<int>(state % static_cast<std::uint64_t>(n - l));
            total += st.query(l, r);
        }
        bench_sink = total;
    });

    run_benchmark("dijkstra", "V=1e5, E=1e5", [] {
        const int n = 100'000;
        std::vector<std::vector<std::pair<int, long long>>> adj(static_cast<std::size_t>(n));
        for (int i = 0; i < n; ++i) {
            adj[static_cast<std::size_t>(i)].push_back({(i + 1) % n, (i % 9) + 1});
        }
        auto dist = psl::dijkstra(adj, 0);
        bench_sink = dist[static_cast<std::size_t>(n - 1)];
    });

    run_benchmark("sieve_of_eratosthenes", "n=1e7", [] {
        auto primes = psl::sieve_of_eratosthenes(10'000'000);
        long long count = 0;
        for (bool is_prime : primes) {
            if (is_prime)
                ++count;
        }
        bench_sink = count;
    });

    run_benchmark("UnionFind::unite", "n=1e6", [] {
        psl::UnionFind dsu(1'000'000);
        for (int i = 1; i < 1'000'000; ++i) {
            dsu.unite(i - 1, i);
        }
        bench_sink = static_cast<long long>(dsu.components());
    });

    std::cout << "(sink=" << bench_sink << ")\n";
    return 0;
}
