#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief MinCount
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/MinCount.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
template <class T = int, class Count = int> struct MinCount {
    struct S { T min; Count count = 1; };
    using F = T;
    static S op(S a, S b) { return a.min != b.min ? (a.min < b.min ? a : b) : S{a.min, a.count + b.count}; }
    static S e() { return {std::numeric_limits<T>::max(), 0}; }
    // 重みは正. 単位元には加算しない.
    static S mapping(F f, S x) { if (x.count) x.min += f; return x; }
    static F composition(F f, F g) { return f + g; }
    static F id() { return 0; }
};

namespace monoid {
using ::MinCount;
}
