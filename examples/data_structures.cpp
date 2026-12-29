#include <psl/psl.hpp>
#include <iostream>
#include <vector>

int main() {
    std::vector<long long> data = {5, 2, 8, 1, 9, 3};

    psl::SegmentTree<long long> seg(data, 0);
    std::cout << "SegmentTree sum [1, 5): " << seg.query(1, 5) << '\n';
    seg.update(3, 10);
    std::cout << "SegmentTree sum after update: " << seg.query(0, 6) << '\n';

    psl::FenwickTree bit(data);
    std::cout << "Fenwick prefix(3): " << bit.prefix_sum(3) << '\n';

    psl::SparseTable<long long> sparse(data);
    std::cout << "SparseTable min [0, 6): " << sparse.query(0, 6) << '\n';
}
