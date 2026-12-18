#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Convex Hull Trick (傾きは広義単調減少, 最小値)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/ConvexHullTrick.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
// query は O(log n), x が広義単調増加なら query_monotone が償却 O(1).
template <class T = long long> struct ConvexHullTrick {
  private:
    using Wide = std::conditional_t<std::is_integral_v<T>, __int128_t, long double>;

    struct Line {
        T a, b;

        Wide eval(T x) const { return Wide(a) * x + b; }
    };

    std::deque<Line> q;

    static bool redundant(Line x, Line y, Line z) {
        return (Wide(y.b) - x.b) * (Wide(y.a) - z.a) >= (Wide(z.b) - y.b) * (Wide(x.a) - y.a);
    }

  public:
    void add_line(T a, T b) {
        assert(q.empty() || q.back().a >= a);
        if (!q.empty() && q.back().a == a) {
            if (q.back().b <= b) return;
            q.pop_back();
        }
        while (q.size() >= 2 && redundant(q[q.size() - 2], q.back(), {a, b})) q.pop_back();
        q.push_back({a, b});
    }

    T query(T x) const {
        assert(!q.empty());
        int l = 0, r = int(q.size()) - 1;
        while (l < r) {
            int m = (l + r) / 2;
            if (q[m].eval(x) <= q[m + 1].eval(x))
                r = m;
            else
                l = m + 1;
        }
        return T(q[l].eval(x));
    }

    T query_monotone(T x) {
        assert(!q.empty());
        while (q.size() > 1 && q[0].eval(x) >= q[1].eval(x)) q.pop_front();
        return T(q.front().eval(x));
    }
};
