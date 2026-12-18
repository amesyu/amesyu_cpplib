#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../monoid/Monoid.hpp"

/**
 * @brief Disjoint Sparse Table
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/DisjointSparseTable.hpp
 * @date 2026-12-18 22:43 (JST)
 * @commit 3fdcf2c
 * @note 構築 O(N log N), クエリ O(1). op は結合的であればよい (冪等性は不要)
 */
template <monoid::Monoid M>
struct DisjointSparseTable {
    using S = typename M::S;

    DisjointSparseTable() : DisjointSparseTable(0) {}
    DisjointSparseTable(int n) : DisjointSparseTable(std::vector<S>(n, M::e())) {}
    DisjointSparseTable(const std::vector<S>& v) : n((int)v.size() + 2), t() {
        const int h = 32 - __builtin_clz(n - 1);
        t.assign(h, std::vector<S>(n, M::e()));
        for(int k = 1; k < h; ++k) {
            auto &s = t[k];
            const int w = 1 << k;
            for(int i = w; i < n; i += w * 2) {
                for(int j = i - 1; j > i - w; --j) {
                    s[j - 1] = M::op(v[j - 1], s[j]);
                }
                const int m = std::min(i + w - 1, n - 1);
                for(int j = i; j < m; ++j) {
                    s[j + 1] = M::op(s[j], v[j - 1]);
                }
            }
        }
    }
    S get(int p) const {
        assert(0 <= p && p < n - 2);
        return prod(p, p + 1);
    }
    // [l, r)
    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= n - 2);
        if (l == r) return M::e();
        r++;
        const auto &s = t[31 - __builtin_clz(l ^ r)];
        return M::op(s[l], s[r]);
    }
    int size() const { return n - 2; }
private:
    int n;
    std::vector<std::vector<S>> t;
};
