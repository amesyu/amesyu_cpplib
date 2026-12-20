#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/geometry/Geometry2D.hpp"
#include "../../src/geometry/Geometry3D.hpp"
using namespace std;
using namespace geometry;

void test_arg_sort() {
    Polygon p{{0, 1}, {1, 2}, {3, 1}, {1, 0}, {1, 1}, {2, 1}, {2, 1}, {0, 0}};
    arg_sort(p, {1, 1});
    assert((p == Polygon{{0, 0}, {1, 0}, {1, 1}, {2, 1}, {2, 1}, {3, 1}, {1, 2}, {0, 1}}));
}

void test_count_points_in_triangles() {
    // 全ての頂点順、重複点、縦辺、線分や一点に退化した場合も調べる。
    Polygon a{{0, 0}, {0, 0}, {0, 4}, {4, 0}, {4, 4}, {0, 2}, {2, 2}, {3, 1}};
    Polygon b{{0, 0}, {0, 2}, {1, 1}, {2, 2}, {4, 4}};
    for (int x = -1; x <= 5; ++x)
        for (int y = -1; y <= 5; ++y) b.push_back({Real(x), Real(y)});
    CountPointsInTriangles counter(a, b);
    int n = a.size();
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            for (int k = 0; k < n; ++k) {
                Polygon t{a[i], a[j], a[k]};
                int inside = 0, boundary = 0;
                for (Point p : b) {
                    int side = contains(t, p);
                    inside += side > 0;
                    boundary += side == 0;
                }
                assert(counter.query(i, j, k) == inside);
                assert(counter.query(i, j, k, true) == inside + boundary);
            }
    assert(CountPointsInTriangles(a, {}).query(0, 2, 3, true) == 0);
}

void test_minimum_enclosing_circle() {
    auto check = [](const Polygon& p, Point center, Real radius) {
        auto c = minimum_enclosing_circle(p);
        assert(equal(c.center, center) && abs(c.radius - radius) < eps);
        for (Point x : p) assert(c.contains(x) >= 0);
    };
    check({}, {}, 0);
    check({{2, 3}, {2, 3}}, {2, 3}, 0);
    check({{-3, 1}, {0, 1}, {5, 1}, {-3, 1}}, {1, 1}, 4);
    check({{-2, 0}, {2, 0}, {0, 1}}, {}, 2);
    check({{0, 0}, {4, 0}, {2, 4}}, {2, 1.5L}, 2.5L);
    check({{0, 0}, {4e-8L, 0}, {2e-8L, 4e-8L}}, {2e-8L, 1.5e-8L}, 2.5e-8L);
    check({{1e15L, 0}, {1e15L + 4, 0}, {1e15L + 2, 4}}, {1e15L + 2, 1.5L}, 2.5L);

    // 中心の候補 (各点、各辺の中点、各三角形の外心) を全列挙して照合する。
    mt19937 rng(17);
    for (int it = 0; it < 200; ++it) {
        Polygon p(1 + rng() % 9);
        for (auto& x : p) x = {Real(rng() % 15), Real(rng() % 15)};
        Real best = numeric_limits<Real>::infinity();
        auto consider = [&](Point center) {
            Real r = 0;
            for (Point x : p) r = max(r, distance(center, x));
            best = min(best, r);
        };
        auto bisector = [](Point x, Point y) {
            Point m = (x + y) / 2;
            return Line(m, m + perpendicular(y - x));
        };
        for (Point x : p) {
            for (Point y : p) {
                consider((x + y) / 2);
                for (Point z : p)
                    if (ccw(x, y, z)) consider(intersection(bisector(x, y), bisector(x, z)).at(0));
            }
        }
        auto c = minimum_enclosing_circle(p);
        assert(abs(c.radius - best) < eps);
        for (Point x : p) assert(c.contains(x) >= 0);
    }
}

void test_common_tangents() {
    auto check = [](Circle a, Circle b, int outer, int inner) {
        for (int order = 0; order < 2; ++order) {
            auto lines = common_tangents(a, b);
            assert(int(lines.size()) == outer + inner);
            for (int i = 0; i < int(lines.size()); ++i) {
                Line l = lines[i];
                assert(abs(distance(l, a.center) - a.radius) < eps);
                assert(abs(distance(l, b.center) - b.radius) < eps);
                assert(equal(l.a, projection(l, a.center)));
                int side = ccw(l.a, l.b, a.center) * ccw(l.a, l.b, b.center);
                assert((side < 0) == (i >= outer));
                for (int j = 0; j < i; ++j)
                    assert(!parallel(l, lines[j]) || !l.contains(lines[j].a));
            }
            swap(a, b);
        }
    };
    Circle a({1, -2}, 3);
    check(a, Circle({7, 6}, 2), 2, 2);
    check(a, Circle({4, 2}, 2), 2, 1);
    check(a, Circle({1, 1}, 2), 2, 0);
    check(a, Circle({2, -2}, 2), 1, 0);
    check(a, Circle({1.5L, -2}, 2), 0, 0);
    check(a, Circle(a.center, 2), 0, 0);
    check(a, a, 0, 0);
    check(a, Circle({1, 6}, 3), 2, 2);
    check(a, Circle({4, 2}, 0), 2, 0);
    check(a, Circle({1, 1}, 0), 1, 0);
    check(a, Circle({2, -2}, 0), 0, 0);
    check(Circle({0, 0}, 0), Circle({2, 3}, 0), 1, 0);
    check(Circle({0, 0}, 0), Circle({0, 0}, 0), 0, 0);
}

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
    test_arg_sort();
    test_count_points_in_triangles();
    test_minimum_enclosing_circle();
    test_common_tangents();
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
