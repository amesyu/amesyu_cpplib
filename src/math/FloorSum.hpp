#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief FloorSum
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/FloorSum.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 * @note sum_{0 <= i < n} floor((a * i + b) / m), 0 <= a, b
 */
template<class T>
T floor_sum(T n, T m, T a, T b) {
    using Wide = std::conditional_t<(sizeof(T) <= 8), __uint128_t, T>;
    T res = 0;
    while (n > 0) {
        if (a >= m) {
            T pairs = n % 2 == 0 ? n / 2 * (n - 1) : n * ((n - 1) / 2);
            res += pairs * (a / m);
            a %= m;
        }
        if (b >= m) {
            res += n * (b / m);
            b %= m;
        }
        Wide top = Wide(a) * n + b;
        if (top < Wide(m)) break;
        n = T(top / m);
        b = T(top % m);
        std::swap(a, m);
    }
    return res;
}

// TODO: floor_prod (モノイド版)
/*
template <std::integral I, class Monoid, std::integral SafeInteger = __uint128_t>
Monoid floor_prod(I n, I m, I a, I b, Monoid x, Monoid y) {
    x *= monoid_pow(y, a / m);
    a %= m;

    const auto prefix_prod{monoid_pow(y, b / m)};
    b %= m;

    const auto y_max{static_cast<SafeInteger>(a) * n + b};
    if (y_max < m)
        return prefix_prod * monoid_pow(x, n);

    return prefix_prod * floor_prod(static_cast<I>(y_max / m) - 1, a, m, m + a - b - 1, y, x) * y * monoid_pow(x, static_cast<I>(y_max % m) / a);
}
*/
