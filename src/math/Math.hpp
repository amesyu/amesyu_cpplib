#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Math (mod, pow, extended gcd)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/Math.hpp
 * @date 2026-12-17 16:43 (JST)
 * @commit 9af20d1
 */

// 非負の剰余
inline long long mod(long long a, long long m) {
    assert(m > 0);
    a %= m;
    return a < 0 ? a + m : a;
}

// n^k (T は乗算が定義された型)
template<class T>
T ipow(T n, long long k) {
    assert(k >= 0);
    T res(1);
    while (k > 0) {
        if (k & 1) res = res * n;
        k >>= 1;
        if (k) n = n * n;
    }
    return res;
}

// ax + by = gcd(a, b) となる (x, y) を求め, gcd(a, b) を返す
inline long long extGcd(long long a, long long b, long long &p, long long &q) {
    if (b == 0) { p = 1; q = 0; return a; }
    long long d = extGcd(b, a % b, q, p);
    q -= a / b * p;
    return d;
}
