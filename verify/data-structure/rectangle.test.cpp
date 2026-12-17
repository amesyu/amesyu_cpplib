#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/data-structure/AreaOfUnionOfRectangles.hpp"
using namespace std;

void test() {
    using M = MinCount<int, long long>;
    assert(M::mapping(1, M::e()).count == 0);
    assert(M::op({3, 5}, {3, 7}).count == 12);
    lazy_segtree<M::S, M::op, M::e, M::F, M::mapping, M::composition, M::id> seg(
        vector<M::S>{{3}, {1}, {5}, {1}, {4}});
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
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
