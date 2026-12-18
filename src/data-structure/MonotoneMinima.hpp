#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Monotone Minima (各行の最左の最小列が広義単調増加)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/MonotoneMinima.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
// better(i,j,k) は行 i の列 j が列 k より良ければ true.
template <class Better> std::vector<int> monotone_minima(int h, int w, Better better) {
    assert(h >= 0 && (h == 0 || w > 0));
    std::vector<int> ans(h);
    auto solve = [&](auto&& self, int u, int d, int l, int r) -> void {
        if (u >= d) return;
        int i = (u + d) / 2, best = l;
        for (int j = l + 1; j < r; ++j)
            if (better(i, j, best)) best = j;
        ans[i] = best;
        self(self, u, i, l, best + 1);
        self(self, i + 1, d, best, r);
    };
    solve(solve, 0, h, 0, w);
    return ans;
}
