#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/geometry/Geometry2D.hpp"
#include "../../src/geometry/Geometry3D.hpp"
using namespace std;
using namespace geometry;

void test_circle_segment() {
    Circle c({0, 0}, 1);
    // 原点を通る長い斜めの線分。外積で共線性を再判定すると交点を失う。
    for (Real scale : {1000.L, 1000000.L}) {
        Point d{scale, 10 * scale};
        for (Segment s : {Segment{{-d.x, -d.y}, d}, Segment{d, {-d.x, -d.y}}}) {
            auto points = intersection(c, s);
            assert(intersects(c, s) && points.size() == 2);
            Point unit = d / length(d);
            if (s.a.x > 0) unit = unit * -1;
            assert(equal(points[0], unit * -1) && equal(points[1], unit));
        }
    }
    assert(intersection(c, Segment{{0, 0}, {2, 0}}).size() == 1);
    assert(intersection(c, Segment{{1, 0}, {2, 0}}).size() == 1);
    assert(intersection(c, Segment{{1, 0}, {1, 0}}).size() == 1);
    assert(intersection(c, Segment{{-1, 1}, {1, 1}}).size() == 1);
    assert(intersection(c, Segment{{-0.5L, 0}, {0.5L, 0}}).empty());
    assert(intersection(c, Segment{{1 + 10 * eps, 0}, {2, 0}}).empty());
}

void test() {
    test_circle_segment();
    mt19937 rng(13);
    for (int it = 0; it < 200; ++it) {
        Polygon p;
        for (int i = 0; i < 50; ++i) p.push_back({Real(rng() % 23), Real(rng() % 23)});
        auto a = convex_hull(p), b = graham_scan(p);
        assert(is_convex(a) && area(a) == area(b));
        Real best = 0;
        for (Point x : p) {
            assert(contains(a, x) >= 0);
            for (Point y : p) best = max(best, distance(x, y));
        }
        assert(abs(convex_diameter(a) - best) < eps);
    }
    Line h({0, 0}, {1, 0}), v({2, -1}, {2, 1});
    Segment s{{1, 0}, {4, 0}}, t{{2, 0}, {5, 0}}, u{{3, 2}, {3, -1}};
    assert(equal(intersection(h, v).at(0), {2, 0}));
    assert(intersection(h, s).size() == 2);
    assert(intersection(s, t).size() == 2);
    assert(equal(intersection(t, u).at(0), {3, 0}));
    assert(intersection(s, Segment{{2, 0}, {2, 0}}).size() == 1);
    Circle c({0, 0}, 2);
    assert(intersection(c, h).size() == 2 && intersection(c, v).size() == 1);
    assert(intersection(c, s).size() == 1 && intersection(c, u).empty());
    assert(intersection(c, Circle({3, 0}, 2)).size() == 2);
    assert(intersection(c, Circle({4, 0}, 2)).size() == 1);
    assert(intersection(c, Circle({1, 0}, 1)).size() == 1);
    assert(intersects(c, c) && intersection(c, c).empty());
    Plane plane({0, 0, 0}, {1, 0, 0}, {0, 1, 0});
    assert(plane.signed_distance({0, 0, 3}) == 3);
    assert((plane.projection({2, 4, 3}) == Point3D{2, 4, 0}));
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
