#define PROBLEM "https://judge.yosupo.jp/problem/enumerate_primes"
#include "../../src/math/Eratosthenes.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int limit, stride, offset;
    std::cin >> limit >> stride >> offset;
    auto primes = enumerate_primes(limit);
    int count = (int(primes.size()) + stride - 1 - offset) / stride;
    std::cout << primes.size() << ' ' << count << '\n';
    for (int index = offset; index < int(primes.size()); index += stride)
        std::cout << primes[index] << ' ';
    std::cout << '\n';
}
