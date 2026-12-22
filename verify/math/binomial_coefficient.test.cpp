#define PROBLEM "https://judge.yosupo.jp/problem/binomial_coefficient"
#include "../../src/math/BinomArbitraryMod.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int queries, modulus;
    std::cin >> queries >> modulus;
    BinomArbitraryMod binom(LLONG_MAX, modulus);
    while (queries--) {
        long long row, column;
        std::cin >> row >> column;
        std::cout << binom.get(row, column) << '\n';
    }
}
