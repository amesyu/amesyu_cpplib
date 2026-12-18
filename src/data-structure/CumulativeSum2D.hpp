#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 二次元累積和 ([x1,x2) × [y1,y2))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/CumulativeSum2D.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class T = long long> struct CumulativeSum2D {
    template <class U>
    CumulativeSum2D(const std::vector<std::vector<U>>& a)
        : h(a.size()), w(h ? a[0].size() : 0), d(h + 1, std::vector<T>(w + 1)) {
        for (int i = 0; i < h; ++i) {
            assert(int(a[i].size()) == w);
            for (int j = 0; j < w; ++j)
                d[i + 1][j + 1] = d[i][j + 1] + d[i + 1][j] - d[i][j] + T(a[i][j]);
        }
    }

    T prod(int x1, int y1, int x2, int y2) const {
        assert(0 <= x1 && x1 <= x2 && x2 <= h && 0 <= y1 && y1 <= y2 && y2 <= w);
        return d[x2][y2] - d[x1][y2] - d[x2][y1] + d[x1][y1];
    }

  private:
    int h, w;
    std::vector<std::vector<T>> d;
};
