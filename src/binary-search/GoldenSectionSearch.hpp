#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief GoldenSectionSearch
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/binary-search/GoldenSectionSearch.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <std::floating_point T, class F, class Compare = std::less<>>
T golden_section_search(T l, T r, F f, Compare better = {}, int iterations = 100) {
    assert(l <= r);
    const T ratio = (std::sqrt(T(5)) - 1) / 2;
    T a = r - ratio * (r - l), b = l + ratio * (r - l);
    auto x = f(a), y = f(b);
    for (int i = 0; i < iterations; ++i) {
        if (better(x, y)) {
            r = b;
            b = a;
            y = x;
            a = r - ratio * (r - l);
            x = f(a);
        } else {
            l = a;
            a = b;
            x = y;
            b = l + ratio * (r - l);
            y = f(b);
        }
    }
    return std::midpoint(l, r);
}
