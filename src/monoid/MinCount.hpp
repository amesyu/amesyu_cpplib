#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief MinCount (区間加算・最小値とその重みの総和)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/MinCount.hpp
 * @date 2026-12-18 22:43 (JST)
 * @commit 3fdcf2c
 */
template <class T = int, class Count = int> struct MinCount {
    struct S {
        T min;
        Count count = 1;
    };

    using F = T;

    static S op(S a, S b) {
        if (a.min != b.min) return a.min < b.min ? a : b;
        return {a.min, a.count + b.count};
    }

    static S e() { return {std::numeric_limits<T>::max(), 0}; }

    static S mapping(F f, S x) {
        // 重みは正. 単位元には加算しない.
        if (x.count != 0) x.min += f;
        return x;
    }

    static F composition(F f, F g) { return f + g; }

    static F id() { return 0; }
};
