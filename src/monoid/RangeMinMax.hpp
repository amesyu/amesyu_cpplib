#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Min.hpp"
#include "Max.hpp"

/**
 * @brief 区間 chmin・chmax・加算・代入と区間最小値・最大値
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/RangeMinMax.hpp
 * @date 2026-12-18 22:52 (JST)
 * @commit 36d8419
 */
namespace monoid {
template <class T = long long> struct RangeMinMax {
    struct S {
        T min;
        T max = min;

        bool empty() const { return min > max; }
    };

    static S op(S a, S b) { return {std::min(a.min, b.min), std::max(a.max, b.max)}; }
    static S e() { return {Min<T>::e(), Max<T>::e()}; }
};

template <class T = long long> struct RangeChmin : RangeMinMax<T> {
    using S = typename RangeMinMax<T>::S;
    using F = T;

    static S mapping(F f, S x) {
        if (x.empty()) return x;
        return {std::min(x.min, f), std::min(x.max, f)};
    }
    static F composition(F f, F g) { return std::min(f, g); }
    static F id() { return Min<T>::e(); }
};

template <class T = long long> struct RangeChmax : RangeMinMax<T> {
    using S = typename RangeMinMax<T>::S;
    using F = T;

    static S mapping(F f, S x) {
        if (x.empty()) return x;
        return {std::max(x.min, f), std::max(x.max, f)};
    }
    static F composition(F f, F g) { return std::max(f, g); }
    static F id() { return Max<T>::e(); }
};

// 上限・下限を同じ木で更新する。単調な写像なので端点の変換だけで合成できる。
template <class T = long long> struct RangeClamp : RangeMinMax<T> {
    using S = typename RangeMinMax<T>::S;
    using F = S;

    static S mapping(F f, S x) {
        assert(!f.empty());
        if (x.empty()) return x;
        return {std::clamp(x.min, f.min, f.max), std::clamp(x.max, f.min, f.max)};
    }
    static F composition(F f, F g) { return mapping(f, g); }
    static F id() { return {Max<T>::e(), Min<T>::e()}; }

    static F chmin(T x) { return {Max<T>::e(), x}; }
    static F chmax(T x) { return {x, Min<T>::e()}; }
    static F set(T x) { return {x, x}; }
};

template <class T = long long> struct RangeAddMinMax : RangeMinMax<T> {
    using S = typename RangeMinMax<T>::S;
    using F = T;

    static S mapping(F f, S x) {
        if (x.empty()) return x;
        return {T(x.min + f), T(x.max + f)};
    }
    static F composition(F f, F g) { return f + g; }
    static F id() { return T(0); }
};

template <class T = long long> struct RangeSetMinMax : RangeMinMax<T> {
    using S = typename RangeMinMax<T>::S;
    using F = std::optional<T>;

    static S mapping(F f, S x) { return f && !x.empty() ? S{*f} : x; }
    static F composition(F f, F g) { return f ? f : g; }
    static F id() { return std::nullopt; }
};
} // namespace monoid
