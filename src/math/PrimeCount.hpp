#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 素数計数関数 π(n) (商ごとの篩, 空間 O(√n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/PrimeCount.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
// n/i の異なる値だけを大きい順に保持する.
inline long long prime_count(long long n) {
    if (n < 2) return 0;
    long long s = std::sqrt((long double)n);
    while (s > n / s) --s;
    while (s + 1 <= n / (s + 1)) ++s;
    std::vector<long long> v, c;
    for (long long i = 1; i <= n;) {
        long long x = n / i;
        v.push_back(x);
        c.push_back(x - 1);
        if (x == 1) break;
        i = n / x + 1;
    }
    auto index = [&](long long x) { return x <= s ? v.size() - x : size_t(n / x - 1); };
    for (long long p = 2; p <= s; ++p) {
        long long before = c[index(p - 1)];
        if (c[index(p)] == before) continue;
        for (size_t i = 0; v[i] >= p * p; ++i) c[i] -= c[index(v[i] / p)] - before;
    }
    return c.front();
}
