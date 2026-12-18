#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../segment-tree/SegmentTree.hpp"

/**
 * @brief Range Mex Query (オフライン, O((n+q) log n))
 * @date 2026-12-18 22:43 (JST)
 * @commit 3fdcf2c
 */
struct RangeMexQuery {
    explicit RangeMexQuery(const std::vector<int>& a) : a(a), queries(a.size() + 1) {}

    int add(int l, int r) {
        assert(0 <= l && l <= r && r <= int(a.size()));
        queries[r].emplace_back(l, q);
        return q++;
    }

    std::vector<int> run() const {
        int n = a.size();
        segtree<Min> last(std::vector<int>(n + 1, -1));
        std::vector<int> ans(q);
        for (int r = 0; r <= n; ++r) {
            if (r && 0 <= a[r - 1] && a[r - 1] < n) last.set(a[r - 1], r - 1);
            for (auto [l, i] : queries[r])
                ans[i] = last.max_right(0, [l](int p) { return p >= l; });
        }
        return ans;
    }

  private:
    struct Min {
        using S = int;
        static S op(S x, S y) { return std::min(x, y); }
        static S e() { return INT_MAX; }
    };

    int q = 0;
    std::vector<int> a;
    std::vector<std::vector<std::pair<int, int>>> queries;
};
