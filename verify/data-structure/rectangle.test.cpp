#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/data-structure/AreaOfUnionOfRectangles.hpp"
#include "../../src/data-structure/RectangleSum.hpp"
#include "../../src/data-structure/StaticRectangleAddRectangleSum.hpp"
using namespace std;

void test_rectangle_sum() {
    RectangleSum<long long, long long> points;
    StaticRectangleAddRectangleSum<long long, __int128_t> rects;
    assert(points.run().empty() && rects.run().empty());
    const long long m = 1LL << 40;
    points.query(-m, m, 0, 2);
    rects.query(-m, m, 0, 2);
    assert(points.run()[0] == 0 && rects.run()[0] == 0);
    points.add(-m, 0, 3);
    points.add(-m, 0, -1);
    points.add(m, 1, 4);
    points.add(0, 2, 8);
    rects.add(-m, m, -m, m, 3);
    rects.add(-m, m, 1, 1, 5);
    assert(points.run()[0] == 2 && rects.run()[0] == 12 * m);

    mt19937 rng(42);
    auto coord = [&]() { return int(rng() % 11) - 5; };
    for (int t = 0; t < 300; ++t) {
        RectangleSum<int, long long> ps;
        StaticRectangleAddRectangleSum<int, long long> rs;
        long long p[11][11] = {}, a[11][11] = {};
        for (int i = rng() % 20; i > 0; --i) {
            int l = coord(), r = coord(), d = coord(), u = coord(), w = coord();
            if (l > r) swap(l, r);
            if (d > u) swap(d, u);
            ps.add(l, d, w);
            p[l + 5][d + 5] += w;
            rs.add(l, r, d, u, w);
            for (int x = l; x < r; ++x)
                for (int y = d; y < u; ++y) a[x + 5][y + 5] += w;
        }
        vector<long long> expected_p, expected_a;
        for (int i = 0; i < 20; ++i) {
            int l = coord(), r = coord(), d = coord(), u = coord();
            if (l > r) swap(l, r);
            if (d > u) swap(d, u);
            int pi = ps.query(l, r, d, u), ri = rs.query(l, r, d, u);
            assert(pi == i && ri == i);
            long long sp = 0, sa = 0;
            for (int x = l; x < r; ++x)
                for (int y = d; y < u; ++y) {
                    sp += p[x + 5][y + 5];
                    sa += a[x + 5][y + 5];
                }
            expected_p.push_back(sp);
            expected_a.push_back(sa);
        }
        assert(ps.run() == expected_p && rs.run() == expected_a);
    }
}

void test() {
    using M = MinCount<int, long long>;
    assert(M::mapping(1, M::e()).count == 0);
    assert(M::op({3, 5}, {3, 7}).count == 12);
    lazy_segtree<M> seg(vector<M::S>{{3}, {1}, {5}, {1}, {4}});
    assert(seg.all_prod().min == 1 && seg.all_prod().count == 2);
    seg.apply(1, 3, -2);
    assert(seg.prod(0, 4).min == -1 && seg.prod(0, 4).count == 1);
    assert(seg.prod(3, 3).count == 0);

    AreaOfUnionOfRectangles<long long> large;
    for (int i = 0; i < 2; ++i) large.add(-1000000000, -1000000000, 1000000000, 1000000000);
    assert(large.run() == 4000000000000000000LL);
    IntervalUnion<long long> intervals({-10, 0, 4, 5});
    intervals.add_interval(-10, 4);
    intervals.add_interval(0, 5);
    assert(intervals.count_cover() == 15);
    intervals.rem_interval(-10, 4);
    assert(intervals.count_cover() == 5);
    intervals.rem_interval(0, 5);
    assert(intervals.count_cover() == 0);
    mt19937 rng(32);
    for (int t = 0; t < 300; ++t) {
        AreaOfUnionOfRectangles<long long> area;
        set<pair<int, int>> cells;
        for (int i = rng() % 18; i > 0; --i) {
            int l = int(rng() % 13) - 6, r = int(rng() % 13) - 6, d = int(rng() % 13) - 6,
                u = int(rng() % 13) - 6;
            if (l > r) swap(l, r);
            if (d > u) swap(d, u);
            area.add(l, d, r, u);
            for (int x = l; x < r; ++x)
                for (int y = d; y < u; ++y) cells.emplace(x, y);
        }
        assert(area.run() == (long long)cells.size());
    }
}

int main() {
    test();
    test_rectangle_sum();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
