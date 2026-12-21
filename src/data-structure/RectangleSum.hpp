#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../fenwick-tree/FenwickTree.hpp"
#include "CompressHelper.hpp"

/**
 * @brief RectangleSum
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/RectangleSum.hpp
 * @date 2026-12-21 18:07 (JST)
 * @commit 5a5c418
 */
namespace rectangle_sum_detail {
template <class Coord, class T> struct Sweep {
    struct Point {
        Coord x, y;
        T w;
    };
    struct Query {
        Coord l, r, d, u;
    };
    std::vector<Point> points;
    std::vector<Query> queries;

    int query(Coord l, Coord r, Coord d, Coord u) {
        assert(l <= r && d <= u);
        queries.push_back({l, r, d, u});
        return int(queries.size()) - 1;
    }

    template <class S, class Make, class Eval>
    std::vector<T> run(Make make, Eval eval) const {
        std::vector<T> ans(queries.size(), T(0));
        if (points.empty() || queries.empty()) return ans;

        auto ps = points;
        std::ranges::sort(ps, {}, &Point::x);
        std::vector<Coord> ys;
        ys.reserve(ps.size());
        for (const auto& p : ps) ys.push_back(p.y);
        CompressHelper<Coord> cy(std::move(ys));
        FenwickTree<S> bit(cy.size());

        struct Event {
            Coord x;
            int id;
            bool right;
        };
        std::vector<Event> events;
        events.reserve(2 * queries.size());
        for (int i = 0; i < int(queries.size()); ++i) {
            auto [l, r, d, u] = queries[i];
            if (l == r || d == u) continue;
            events.push_back({l, i, false});
            events.push_back({r, i, true});
        }
        std::ranges::sort(events, {}, &Event::x);

        auto it = ps.begin();
        for (auto [x, id, right] : events) {
            // x 未満の点だけを反映し, y 未満の累積和を評価する.
            while (it != ps.end() && it->x < x) {
                bit.add(cy.get(it->y), make(it->x, it->y, it->w));
                ++it;
            }
            const auto& q = queries[id];
            T sum = eval(x, q.u, bit.get(cy.get(q.u))) - eval(x, q.d, bit.get(cy.get(q.d)));
            ans[id] = right ? sum - ans[id] : sum;
        }
        return ans;
    }
};
}  // namespace rectangle_sum_detail

template <class Coord, class T> struct RectangleSum {
    void add(Coord x, Coord y, T w) { sweep.points.push_back({x, y, w}); }

    int query(Coord l, Coord r, Coord d, Coord u) { return sweep.query(l, r, d, u); }

    std::vector<T> run() const {
        auto identity = [](Coord, Coord, T w) { return w; };
        return sweep.template run<T>(identity, identity);
    }

  private:
    rectangle_sum_detail::Sweep<Coord, T> sweep;
};
