#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../data-structure/HashMap.hpp"

/**
 * @brief BabyStepGiantStep
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/BabyStepGiantStep.hpp
 * @date 2026-12-22 23:32 (JST)
 * @commit 9c1566d
 */
// 32 bit 正整数 m. gcd(a,m) != 1 の間は共通因子を除く.
inline int baby_step_giant_step(int a, int b, int m) {
    assert(m > 0);
    a %= m;
    b %= m;
    if (a < 0) a += m;
    if (b < 0) b += m;
    int offset = 0;
    long long factor = 1 % m;
    while (true) {
        if (factor == b) return offset;
        int g = std::gcd(a, m);
        if (g == 1) break;
        if (b % g) return -1;
        b /= g;
        m /= g;
        factor = factor * (a / g) % m;
        ++offset;
    }
    int k = int(std::sqrt(m)) + 1;
    HashMap<int, int> baby(k);
    long long cur = b, step = 1;
    for (int j = 0; j < k; ++j) {
        baby.insert_or_assign(int(cur), j);
        cur = cur * a % m;
        step = step * a % m;
    }
    for (int i = 1; i <= k; ++i) {
        factor = factor * step % m;
        auto it = baby.find(factor);
        if (it != baby.end()) return 1LL * i * k - it->second + offset;
    }
    return -1;
}
