#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "CompressHelper.hpp"

/**
 * @brief Li Chao Tree (座標先読み, 直線・線分追加, 最小値)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/LiChaoTree.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class T = long long> struct LiChaoTree {
    explicit LiChaoTree(std::vector<T> x) : xs(std::move(x)), tree(4 * xs.size()) {}

    void add_line(T a, T b) { add(1, 0, xs.size(), 0, xs.size(), {a, b}); }

    void add_segment(T l, T r, T a, T b) {
        assert(l <= r);
        add(1, 0, xs.size(), xs.get(l), xs.get(r), {a, b});
    }

    T query(T x) const {
        int i = xs.get(x), l = 0, r = xs.size(), v = 1;
        assert(i < r && xs.teg(i) == x);
        Wide ans = std::numeric_limits<T>::max();
        while (true) {
            ans = std::min(ans, tree[v].eval(x));
            if (r - l == 1) return T(ans);
            int m = (l + r) / 2;
            v = 2 * v + (i >= m);
            if (i < m)
                r = m;
            else
                l = m;
        }
    }

  private:
    using Wide = std::conditional_t<std::is_integral_v<T>, __int128_t, long double>;

    struct Line {
        T a = 0, b = std::numeric_limits<T>::max();

        Wide eval(T x) const { return Wide(a) * x + b; }
    };

    CompressHelper<T> xs;
    std::vector<Line> tree;

    void add(int v, int l, int r, int a, int b, Line f) {
        if (b <= l || r <= a) return;
        int m = (l + r) / 2;
        if (a <= l && r <= b) {
            auto& g = tree[v];
            if (f.eval(xs.teg(m)) < g.eval(xs.teg(m))) std::swap(f, g);
            if (f.eval(xs.teg(l)) < g.eval(xs.teg(l)))
                add(2 * v, l, m, a, b, f);
            else if (f.eval(xs.teg(r - 1)) < g.eval(xs.teg(r - 1)))
                add(2 * v + 1, m, r, a, b, f);
        } else {
            add(2 * v, l, m, a, b, f);
            add(2 * v + 1, m, r, a, b, f);
        }
    }
};
