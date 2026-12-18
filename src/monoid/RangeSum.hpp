#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 区間加算・代入・アフィン変換と区間和
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/RangeSum.hpp
 * @date 2026-12-18 22:52 (JST)
 * @commit 36d8419
 */
namespace monoid {
template <class T = long long> struct RangeSum {
    struct S {
        T sum;
        int len = 1;
    };

    static S op(S a, S b) { return {T(a.sum + b.sum), a.len + b.len}; }
    static S e() { return {T(0), 0}; }
};

template <class T = long long> struct RangeAddSum : RangeSum<T> {
    using S = typename RangeSum<T>::S;
    using F = T;

    static S mapping(F f, S x) { return {T(x.sum + f * T(x.len)), x.len}; }
    static F composition(F f, F g) { return f + g; }
    static F id() { return T(0); }
};

template <class T = long long> struct RangeSetSum : RangeSum<T> {
    using S = typename RangeSum<T>::S;
    using F = std::optional<T>;

    static S mapping(F f, S x) { return f ? S{T(*f * T(x.len)), x.len} : x; }
    static F composition(F f, F g) { return f ? f : g; }
    static F id() { return std::nullopt; }
};

template <class T = long long> struct RangeAffineSum : RangeSum<T> {
    using S = typename RangeSum<T>::S;
    struct F {
        T a, b;
    };

    static S mapping(F f, S x) { return {T(f.a * x.sum + f.b * T(x.len)), x.len}; }
    // f(g(x)) = a_f * (a_g * x + b_g) + b_f
    static F composition(F f, F g) { return {T(f.a * g.a), T(f.a * g.b + f.b)}; }
    static F id() { return {T(1), T(0)}; }

    static F add(T x) { return {T(1), x}; }
    static F mul(T x) { return {x, T(0)}; }
    static F set(T x) { return {T(0), x}; }
};
} // namespace monoid
