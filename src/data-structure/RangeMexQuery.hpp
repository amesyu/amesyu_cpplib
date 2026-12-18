#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../monoid/Min.hpp"
#include "../segment-tree/SegmentTree.hpp"

/**
 * @brief Range Mex Query (オフライン, O((n+q) log n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/RangeMexQuery.hpp
 * @date 2026-12-18 22:52 (JST)
 * @commit 36d8419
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
        segtree<monoid::Min<int>> last(std::vector<int>(n + 1, -1));
        std::vector<int> ans(q);
        for (int r = 0; r <= n; ++r) {
            if (r && 0 <= a[r - 1] && a[r - 1] < n) last.set(a[r - 1], r - 1);
            for (auto [l, i] : queries[r])
                ans[i] = last.max_right(0, [l](int p) { return p >= l; });
        }
        return ans;
    }

  private:
    int q = 0;
    std::vector<int> a;
    std::vector<std::vector<std::pair<int, int>>> queries;
};
