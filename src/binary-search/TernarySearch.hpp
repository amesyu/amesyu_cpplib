#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief TernarySearch
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/binary-search/TernarySearch.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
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
