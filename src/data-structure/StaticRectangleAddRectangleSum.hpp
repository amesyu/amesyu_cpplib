#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "RectangleSum.hpp"

/**
 * @brief StaticRectangleAddRectangleSum
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/StaticRectangleAddRectangleSum.hpp
 * @date 2026-12-21 18:07 (JST)
 * @commit 5a5c418
 */
template <class Coord, class T> struct StaticRectangleAddRectangleSum {
    void add(Coord l, Coord r, Coord d, Coord u, T w) {
        assert(l <= r && d <= u);
        if (l == r || d == u) return;
        sweep.points.push_back({l, d, w});
        sweep.points.push_back({r, d, -w});
        sweep.points.push_back({l, u, -w});
        sweep.points.push_back({r, u, w});
    }

    int query(Coord l, Coord r, Coord d, Coord u) { return sweep.query(l, r, d, u); }

    std::vector<T> run() const {
        // 差分点 (a, b, w) の累積和への寄与 w(x - a)(y - b) を展開する.
        auto make = [](Coord a, Coord b, T w) { return Coeff(T(a), T(b), w); };
        auto eval = [](Coord x, Coord y, const Coeff& c) {
            return (c.w * T(x) - c.wa) * T(y) - c.wb * T(x) + c.wab;
        };
        return sweep.template run<Coeff>(make, eval);
    }

  private:
    struct Coeff {
        T w, wa, wb, wab;
        Coeff(int c) : w(0), wa(0), wb(0), wab(c) {}
        Coeff(T a, T b, T w) : w(w), wa(w * a), wb(w * b), wab(wa * b) {}

        Coeff& operator+=(const Coeff& rhs) {
            w += rhs.w;
            wa += rhs.wa;
            wb += rhs.wb;
            wab += rhs.wab;
            return *this;
        }
    };
    rectangle_sum_detail::Sweep<Coord, T> sweep;
};
