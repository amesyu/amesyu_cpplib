#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../monoid/MinCount.hpp"
#include "../segment-tree/LazySegmentTree.hpp"
#include "CompressHelper.hpp"

/**
 * @brief Area of Union of Rectangles (長方形の和集合の面積, O(n log n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/AreaOfUnionOfRectangles.hpp
 * @date 2026-12-18 22:43 (JST)
 * @commit 3fdcf2c
 */
template <class T> struct IntervalUnion {
  private:
    using M = MinCount<int, T>;
    CompressHelper<T> xs;
    lazy_segtree<M> seg;

    void apply(T l, T r, int delta) {
        int a = xs.get(l), b = xs.get(r);
        assert(l <= r && b < xs.size() && xs.teg(a) == l && xs.teg(b) == r);
        seg.apply(a, b, delta);
        assert(seg.all_prod().min >= 0);
    }

  public:
    IntervalUnion(std::vector<T> x) : xs(std::move(x)) {
        std::vector<typename M::S> init;
        for (int i = 1; i < xs.size(); ++i) init.push_back({0, xs.teg(i) - xs.teg(i - 1)});
        seg = decltype(seg)(init);
    }

    void add_interval(T l, T r) { apply(l, r, 1); }

    void rem_interval(T l, T r) { apply(l, r, -1); }

    T count_cover() const {
        if (xs.size() < 2) return 0;
        auto [mn, len] = seg.all_prod();
        // 最小被覆数が 0 のときだけ, その長さを全長から引く.
        return xs.teg(xs.size() - 1) - xs.teg(0) - (mn == 0 ? len : T(0));
    }
};

template <class T> struct AreaOfUnionOfRectangles {
    T H, W;

    struct Rect {
        T l, d, r, u;
    };

    std::vector<Rect> rects;

    AreaOfUnionOfRectangles(T h = 0, T w = 0) : H(h), W(w) {}

    void add(T l, T d, T r, T u) {
        assert(l <= r && d <= u);
        if (l != r && d != u) rects.push_back({l, d, r, u});
    }

    T run() const {
        if (rects.empty()) return 0;

        struct Event {
            T x, d, u;
            int delta;
        };

        std::vector<Event> events;
        std::vector<T> ys;
        for (auto [l, d, r, u] : rects) {
            ys.push_back(d);
            ys.push_back(u);
            events.push_back({l, d, u, 1});
            events.push_back({r, d, u, -1});
        }
        std::sort(events.begin(), events.end(),
                  [](const Event& a, const Event& b) { return a.x < b.x; });
        IntervalUnion<T> active(std::move(ys));
        T area = 0, prev = events.front().x;
        for (auto [x, d, u, delta] : events) {
            area += (x - prev) * active.count_cover();
            if (delta > 0)
                active.add_interval(d, u);
            else
                active.rem_interval(d, u);
            prev = x;
        }
        return area;
    }
};
