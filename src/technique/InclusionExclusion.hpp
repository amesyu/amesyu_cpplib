#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief 包除原理 (f(mask) は選んだ集合の共通部分の大きさ)
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
template <class F> auto inclusion_exclusion(int n, F f) {
    assert(0 <= n && n < 64);
    using T = std::decay_t<decltype(f(1ULL))>;
    T ans{};
    for (unsigned long long s = 1; s < (1ULL << n); ++s) {
        if (std::popcount(s) & 1)
            ans += f(s);
        else
            ans -= f(s);
    }
    return ans;
}
