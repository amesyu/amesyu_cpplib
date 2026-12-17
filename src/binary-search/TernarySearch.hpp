#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief 三分探索 (閉区間上の単峰関数の最小点)
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
template <class T, class F, class Compare = std::less<>>
T ternary_search(T l, T r, F f, Compare better = {}, int iterations = 100) {
    assert(l <= r);
    if constexpr (std::integral<T>) {
        while (l < r) {
            T m = std::midpoint(l, r);
            if (better(f(m + 1), f(m)))
                l = m + 1;
            else
                r = m;
        }
        return l;
    } else {
        for (int i = 0; i < iterations; ++i) {
            T a = l + (r - l) / 3, b = r - (r - l) / 3;
            if (better(f(a), f(b)))
                r = b;
            else
                l = a;
        }
        return std::midpoint(l, r);
    }
}
