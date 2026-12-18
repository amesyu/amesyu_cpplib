#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "BitVector.hpp"
#include "CompressHelper.hpp"

/**
 * @brief Wavelet Matrix (座標圧縮付き, クエリ O(log σ))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/WaveletMatrix.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class T> struct WaveletMatrix {
    explicit WaveletMatrix(const std::vector<T>& a) : n(a.size()), xs(a) {
        int h = std::bit_width(unsigned(std::max(0, xs.size() - 1)));
        std::vector<int> v(n);
        for (int i = 0; i < n; ++i) v[i] = xs.get(a[i]);
        for (int b = h - 1; b >= 0; --b) {
            auto& bv = level.emplace_back(n);
            for (int i = 0; i < n; ++i)
                if (v[i] >> b & 1) bv.set(i);
            bv.build();
            std::stable_partition(v.begin(), v.end(), [b](int x) { return !(x >> b & 1); });
        }
    }

    T kth_smallest(int l, int r, int k) const {
        assert(0 <= l && l <= r && r <= n && 0 <= k && k < r - l);
        int x = 0;
        for (const auto& bv : level) {
            int a = bv.rank(l, false), b = bv.rank(r, false);
            x *= 2;
            if (k < b - a)
                l = a, r = b;
            else {
                k -= b - a;
                ++x;
                l += bv.rank(n, false) - a;
                r += bv.rank(n, false) - b;
            }
        }
        return xs.teg(x);
    }

    T kth_largest(int l, int r, int k) const { return kth_smallest(l, r, r - l - 1 - k); }

    // [l,r) で upper 未満の個数
    int range_freq(int l, int r, const T& upper) const {
        assert(0 <= l && l <= r && r <= n);
        int x = xs.get(upper), ans = 0, h = level.size();
        if (x == xs.size()) return r - l;
        for (const auto& bv : level) {
            int a = bv.rank(l, false), b = bv.rank(r, false);
            if (x >> --h & 1) {
                ans += b - a;
                l += bv.rank(n, false) - a;
                r += bv.rank(n, false) - b;
            } else
                l = a, r = b;
        }
        return ans;
    }

    int range_freq(int l, int r, const T& lower, const T& upper) const {
        assert(!(upper < lower));
        return range_freq(l, r, upper) - range_freq(l, r, lower);
    }

    T get(int p) const { return kth_smallest(p, p + 1, 0); }

  private:
    int n;
    CompressHelper<T> xs;
    std::vector<BitVector> level;
};
