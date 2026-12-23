#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/geometry/Geometry2D.hpp"
#include "../../src/geometry/Geometry3D.hpp"
using namespace std;
using namespace geometry;

static_assert(same_as<Integer, long long> && same_as<Real, long double>);
static_assert(convertible_to<Point<Integer>, Point<Real>>);
static_assert(!constructible_from<Point<Integer>, Point<Real>>);
static_assert(!is_assignable_v<Point<Integer>&, Point<Real>>);
static_assert(same_as<decltype(Point{1, 2}), Point<Integer>>);
static_assert(same_as<decltype(Point{1, 2.5L}), Point<Real>>);
static_assert(same_as<decltype(Point<Integer>{} * 2), Point<Integer>>);
static_assert(same_as<decltype(Point<Integer>{} * 0.5), Point<Real>>);
static_assert(same_as<decltype(Point<Integer>{} / 2), Point<Real>>);
static_assert(same_as<decltype(perpendicular(Point<Integer>{})), Point<Integer>>);
static_assert(same_as<decltype(rotate(Point<Integer>{}, 0)), Point<Real>>);
static_assert(same_as<decltype(Circle({0, 0}, 0.5L)), Circle<Real>>);
static_assert(convertible_to<Point<__int128_t>, Point<Real>>);
static_assert(convertible_to<Point3D<Integer>, Point3D<Real>>);
static_assert(!constructible_from<Point3D<Integer>, Point3D<Real>>);

void test_integer_geometry() {
    Point<Integer> p{3, -5};
    Point<Real> q = p;
    assert(equal(q, {3, -5}));
    assert(equal(p / 2, {1.5L, -2.5L}) && equal(p * 0.5L, p / 2));
    assert(equal(rotate(p, numbers::pi_v<Real> / 2), {5, 3}));
    assert(equal(Point<Real>{}, {eps / 2, 0}));

    // 64 bit を超える積どうしの差が 1。
    constexpr Integer n = 10000000000LL;
    Point<Integer> a{n, n - 1}, b{n + 1, n}, o{};
    static_assert(same_as<decltype(cross(a, b)), __int128_t>);
    assert(cross(a, b) == 1 && ccw(o, a, b) == 1);
    assert(dot(a, perpendicular(b)) == -1);
    assert(norm2(a) == __int128_t(n) * (2 * n - 2) + 1);
    Polygon<Integer> triangle{o, b, a};
    assert(signed_area2(triangle) == -1 && area2(triangle) == 1 && area(triangle) == 0.5L);
    assert(convex_hull(triangle).size() == 3 && graham_scan(triangle).size() == 3);
    arg_sort(triangle);
    assert((triangle == Polygon<Integer>{o, a, b}));
    assert(!parallel(Line(o, a), Line(o, b)));
    assert(!orthogonal(Line(o, a), Line(o, perpendicular(b))));

    Line<Integer> l({0, 0}, {2, 1});
    assert(equal(projection(l, {1, 0}), {0.8L, 0.4L}));
    assert(equal(reflection(l, {1, 0}), {0.6L, 0.8L}));
    Segment<Integer> s{{0, 0}, {1, 1}}, t{{0, 1}, {1, 0}};
    assert(intersects(s, t) && equal(intersection(s, t).at(0), {0.5L, 0.5L}));

    // 距離の二乗と半径の二乗の差が 1。
    Circle<Integer> c(o, n), d({2 * n, 1}, n);
    assert(c.contains({n, 1}) == -1);
    assert(!intersects(c, d) && intersection(c, d).empty());
    assert(common_tangents(c, d).size() == 4);
    Line<Integer> near({n, 1}, {n, 2});
    assert(intersects(c, near) && intersection(c, near).size() == 1);
    assert(!intersects(c, Segment<Integer>{{n, 1}, {n, 2}}));

    Point3D<Integer> x{n, n - 1, 0}, y{n + 1, n, 0}, z{0, 0, 1};
    assert(signed_volume6({}, x, y, z) == 1);
    assert(signed_volume({}, x, y, z) == 1.L / 6);
    Plane<Integer> plane({}, {1, 1, 0}, {0, 0, 1});
    assert((plane.projection({1, 0, 0}) == Point3D<Real>{0.5L, 0.5L, 0}));
}

void test_arg_sort() {
    Polygon<Integer> p{{0, 1}, {1, 2}, {3, 1}, {1, 0}, {1, 1}, {2, 1}, {2, 1}, {0, 0}};
    arg_sort(p, {1, 1});
    assert((p == Polygon<Integer>{{0, 0}, {1, 0}, {1, 1}, {2, 1}, {2, 1}, {3, 1}, {1, 2}, {0, 1}}));
}

void test_count_points_in_triangles() {
    // 全ての頂点順、重複点、縦辺、線分や一点に退化した場合も調べる。
    Polygon<Integer> a{{0, 0}, {0, 0}, {0, 4}, {4, 0}, {4, 4}, {0, 2}, {2, 2}, {3, 1}};
    Polygon<Integer> b{{0, 0}, {0, 2}, {1, 1}, {2, 2}, {4, 4}};
    for (int x = -1; x <= 5; ++x)
        for (int y = -1; y <= 5; ++y) b.push_back({x, y});
    CountPointsInTriangles counter(a, b);
    int n = a.size();
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            for (int k = 0; k < n; ++k) {
                Polygon<Integer> t{a[i], a[j], a[k]};
                int inside = 0, boundary = 0;
                for (Point<Integer> p : b) {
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
    auto check = [](const Polygon<Real>& p, Point<Real> center, Real radius) {
        auto c = minimum_enclosing_circle(p);
        assert(equal(c.center, center) && abs(c.radius - radius) < eps);
        for (Point<Real> x : p) assert(c.contains(x) >= 0);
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
        Polygon<Integer> ip(1 + rng() % 9);
        for (auto& x : ip) x = {Integer(rng() % 15), Integer(rng() % 15)};
        Polygon<Real> p(ip.begin(), ip.end());
        Real best = numeric_limits<Real>::infinity();
        auto consider = [&](Point<Real> center) {
            Real r = 0;
            for (Point<Real> x : p) r = max(r, distance(center, x));
            best = min(best, r);
        };
        auto bisector = [](Point<Real> x, Point<Real> y) {
            Point<Real> m = (x + y) / 2;
            return Line<Real>(m, m + perpendicular(y - x));
        };
        for (Point<Real> x : p) {
            for (Point<Real> y : p) {
                consider((x + y) / 2);
                for (Point<Real> z : p)
                    if (ccw(x, y, z)) consider(intersection(bisector(x, y), bisector(x, z)).at(0));
            }
        }
        auto c = minimum_enclosing_circle(p);
        assert(abs(c.radius - best) < eps);
        assert(abs(minimum_enclosing_circle(ip).radius - best) < eps);
        for (Point<Real> x : p) assert(c.contains(x) >= 0);
    }
}

void test_common_tangents() {
    auto check = [](Circle<Real> a, Circle<Real> b, int outer, int inner) {
        for (int order = 0; order < 2; ++order) {
            auto lines = common_tangents(a, b);
            assert(int(lines.size()) == outer + inner);
            for (int i = 0; i < int(lines.size()); ++i) {
                Line<Real> l = lines[i];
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
    Circle<Real> a({1, -2}, 3);
    check(a, Circle<Real>({7, 6}, 2), 2, 2);
    check(a, Circle<Real>({4, 2}, 2), 2, 1);
    check(a, Circle<Real>({1, 1}, 2), 2, 0);
    check(a, Circle<Real>({2, -2}, 2), 1, 0);
    check(a, Circle<Real>({1.5L, -2}, 2), 0, 0);
    check(a, Circle<Real>(a.center, 2), 0, 0);
    check(a, a, 0, 0);
    check(a, Circle<Real>({1, 6}, 3), 2, 2);
    check(a, Circle<Real>({4, 2}, 0), 2, 0);
    check(a, Circle<Real>({1, 1}, 0), 1, 0);
    check(a, Circle<Real>({2, -2}, 0), 0, 0);
    check(Circle<Real>({0, 0}, 0), Circle<Real>({2, 3}, 0), 1, 0);
    check(Circle<Real>({0, 0}, 0), Circle<Real>({0, 0}, 0), 0, 0);
}

void test_circle_segment() {
    // 小さい格子点上の全線分で、端点や点に退化した線分も含めて照合する。
    Polygon<Integer> grid;
    for (int x = -3; x <= 3; ++x)
        for (int y = -3; y <= 3; ++y) grid.push_back({x, y});
    for (auto a : grid) {
        for (auto b : grid) {
            Circle<Integer> circle({}, 2);
            Segment<Integer> segment{a, b};
            auto ps = intersection(circle, segment);
            auto qs = intersection(Circle<Real>({}, 2), Segment<Real>{a, b});
            assert(intersects(circle, segment) == !qs.empty());
            assert(ps.size() == qs.size());
            for (int i = 0; i < int(ps.size()); ++i) assert(equal(ps[i], qs[i]));
        }
    }

    Circle<Real> c({0, 0}, 1);
    // 原点を通る長い斜めの線分。外積で共線性を再判定すると交点を失う。
    for (Real scale : {1000.L, 1000000.L}) {
        Point<Real> d{scale, 10 * scale};
        for (Segment<Real> s : {Segment<Real>{{-d.x, -d.y}, d}, Segment<Real>{d, {-d.x, -d.y}}}) {
            auto points = intersection(c, s);
            assert(intersects(c, s) && points.size() == 2);
            Point<Real> unit = d / length(d);
            if (s.a.x > 0) unit = unit * -1;
            assert(equal(points[0], unit * -1) && equal(points[1], unit));
        }
    }
    assert(intersection(c, Segment<Real>{{0, 0}, {2, 0}}).size() == 1);
    assert(intersection(c, Segment<Real>{{1, 0}, {2, 0}}).size() == 1);
    assert(intersection(c, Segment<Real>{{1, 0}, {1, 0}}).size() == 1);
    assert(intersection(c, Segment<Real>{{-1, 1}, {1, 1}}).size() == 1);
    assert(intersection(c, Segment<Real>{{-0.5L, 0}, {0.5L, 0}}).empty());
    assert(intersection(c, Segment<Real>{{1 + 10 * eps, 0}, {2, 0}}).empty());
}

template <class A, class B>
bool same_points(const A& a, const B& b) {
    if (a.size() != b.size()) return false;
    for (int i = 0; i < int(a.size()); ++i)
        if (!equal(Point<Real>(a[i]), Point<Real>(b[i]))) return false;
    return true;
}

void test_integer_matches_real() {
    // 小さい格子上の全組で、整数版の判定・交点を実数版と照合する。
    Polygon<Integer> grid;
    for (int x = -2; x <= 2; ++x)
        for (int y = -2; y <= 2; ++y) grid.push_back({x, y});
    vector<Segment<Integer>> segments;
    for (auto a : grid)
        for (auto b : grid) segments.push_back({a, b});
    for (auto s : segments) {
        Segment<Real> rs{s.a, s.b};
        for (auto t : segments) {
            Segment<Real> rt{t.a, t.b};
            assert(intersects(s, t) == intersects(rs, rt));
            assert(same_points(intersection(s, t), intersection(rs, rt)));
            assert(abs(distance(s, t) - distance(rs, rt)) < eps);
            if (s.a == s.b) continue;
            Line<Integer> l(s.a, s.b);
            Line<Real> rl(rs.a, rs.b);
            assert(intersects(l, t) == intersects(rl, rt));
            assert(same_points(intersection(l, t), intersection(rl, rt)));
            if (t.a == t.b) continue;
            Line<Integer> m(t.a, t.b);
            Line<Real> rm(rt.a, rt.b);
            assert(intersects(l, m) == intersects(rl, rm));
            assert(intersects(l, m) == (!parallel(l, m) || distance(l, m.a) == 0));
            assert(same_points(intersection(l, m), intersection(rl, rm)));
            assert(abs(distance(l, m) - distance(rl, rm)) < eps);
        }
    }
    for (auto c : grid) {
        for (int r = 0; r <= 3; ++r) {
            Circle<Integer> ci(c, r);
            Circle<Real> cr(c, Real(r));
            for (auto s : segments) {
                if (s.a == s.b) continue;
                Line<Integer> l(s.a, s.b);
                Line<Real> rl(s.a, s.b);
                assert(intersects(ci, l) == intersects(cr, rl));
                assert(same_points(intersection(ci, l), intersection(cr, rl)));
            }
            for (auto d : grid) {
                for (int q = 0; q <= 3; ++q) {
                    Circle<Integer> di(d, q);
                    Circle<Real> dr(d, Real(q));
                    assert(intersects(ci, di) == intersects(cr, dr));
                    assert(same_points(intersection(ci, di), intersection(cr, dr)));
                    auto ti = common_tangents(ci, di), tr = common_tangents(cr, dr);
                    assert(ti.size() == tr.size());
                    for (int i = 0; i < int(ti.size()); ++i)
                        assert(equal(ti[i].a, tr[i].a) && parallel(ti[i], tr[i]));
                }
            }
        }
    }
}

void test_large_coordinates() {
    // |座標| <= 10^9 で 4 次の式まで計算する関数がオーバーフローしないか調べる。
    constexpr Integer m = 1000000000;
    Circle<Integer> c({-m, -m}, 2 * m);
    Line<Integer> l({m, -m}, {-m + 1, m});
    auto points = intersection(c, l);
    assert(intersects(c, l) && points.size() == 2);
    for (auto p : points) assert(abs(distance(p, Point<Real>(c.center)) - c.radius) < 1e-6L);
    assert(intersects(c, Circle<Integer>({m, m}, m)));
    assert(!intersects(c, Circle<Integer>({m, m}, 828427124)));
    assert(intersects(c, Circle<Integer>({m, m}, 828427125)));

    Plane<Integer> plane({-m, -m, -m}, {m, -m, m}, {-m, m, m});
    assert(abs(plane.signed_distance({m, m, -m}) + 4 * m / sqrt(3.L)) < 1e-6L);
    auto q = plane.projection({m, m, -m});
    assert(abs(q.x + m / 3.L) < 1e-6L && abs(q.y + m / 3.L) < 1e-6L && abs(q.z - m / 3.L) < 1e-6L);

    // 角付近に集めた点で、最小包含円を中心候補の全列挙と照合する。
    mt19937_64 rng(23);
    auto coordinate = [&] {
        if (rng() % 3 == 0) return Integer(rng() % (2 * m + 1)) - m;
        Integer d = rng() % 3;
        return rng() % 2 ? m - d : d - m;
    };
    for (int it = 0; it < 500; ++it) {
        Polygon<Integer> p(2 + rng() % 5);
        for (auto& x : p) x = {coordinate(), coordinate()};
        auto mec = minimum_enclosing_circle(p);
        Polygon<Real> r(p.begin(), p.end());
        Real best = numeric_limits<Real>::infinity();
        auto consider = [&](Point<Real> center) {
            Real radius = 0;
            for (auto x : r) radius = max(radius, distance(center, x));
            best = min(best, radius);
        };
        for (auto x : r) {
            for (auto y : r) {
                consider((x + y) / 2);
                for (auto z : r) {
                    if (!ccw(x, y, z)) continue;
                    auto u = y - x, v = z - x;
                    Real d = 2 * cross(u, v);
                    consider(x + Point<Real>{(v.y * norm2(u) - u.y * norm2(v)) / d,
                                             (u.x * norm2(v) - v.x * norm2(u)) / d});
                }
            }
        }
        assert(abs(mec.radius - best) <= best * 1e-12L);
        for (auto x : r) assert(distance(mec.center, x) <= mec.radius);
    }
}

void test_convex_hull() {
    mt19937 rng(29);
    for (int it = 0; it < 3000; ++it) {
        Polygon<Integer> p(1 + rng() % 10);
        for (auto& x : p) x = {Integer(rng() % 5), Integer(rng() % 5)};
        auto hull = convex_hull(p), all = convex_hull(p, true), g = graham_scan(p);
        set<Point<Integer>> distinct(p.begin(), p.end());
        // 頂点が 3 個以上なら反時計回りで、keep_collinear は境界上の全点を残す。
        set<Point<Integer>> boundary;
        for (auto x : distinct)
            if (hull.size() <= 2 || contains(hull, x) == 0) boundary.insert(x);
        assert(set<Point<Integer>>(all.begin(), all.end()) == boundary);
        assert(all.size() == boundary.size());
        if (hull.size() >= 3) {
            int n = hull.size();
            assert(signed_area2(hull) > 0 && signed_area2(all) > 0);
            for (int i = 0; i < n; ++i) assert(ccw(hull[i], hull[(i + 1) % n], hull[(i + 2) % n]) > 0);
            for (auto x : distinct) assert(contains(hull, x) >= 0);
        }
        // graham_scan は始点だけが異なる同じ頂点列を返す。
        assert(g.size() == hull.size());
        auto start = find(g.begin(), g.end(), hull[0]);
        assert(start != g.end());
        rotate(g.begin(), start, g.end());
        if (hull.size() >= 3) assert(g == hull);
        else assert(set<Point<Integer>>(g.begin(), g.end()) == set<Point<Integer>>(hull.begin(), hull.end()));

        // 最遠点対は凸包の始点をずらしても総当たりと一致する。
        Wide<Integer> best = 0;
        for (auto x : p)
            for (auto y : p) best = max(best, norm2(x - y));
        for (int s = 0; s < int(hull.size()); ++s) {
            auto h = hull;
            rotate(h.begin(), h.begin() + s, h.end());
            auto [i, j] = rotating_calipers(h);
            assert(norm2(h[i] - h[j]) == best);
        }
    }
}

void test_polygon() {
    // 凹多角形の内外判定を、格子点ごとの総当たり (半直線との交差) と照合する。
    Polygon<Integer> p{{0, 0}, {6, 0}, {6, 4}, {4, 4}, {4, 2}, {2, 2}, {2, 5}, {0, 5}};
    assert(signed_area2(p) == 2 * (6 * 5 - 2 * 1 - 2 * 3) && !is_convex(p));
    Polygon<Integer> reversed(p.rbegin(), p.rend());
    assert(signed_area2(reversed) == -signed_area2(p) && area2(reversed) == area2(p));
    for (int x = -1; x <= 7; ++x) {
        for (int y = -1; y <= 6; ++y) {
            Point<Integer> q{x, y};
            bool inside = (0 < x && x < 6 && 0 < y && y < 4 && !(2 <= x && x <= 4 && y >= 2)) ||
                          (0 < x && x < 2 && 0 < y && y < 5);
            bool boundary = false;
            for (int i = 0; i < int(p.size()); ++i)
                boundary |= Segment<Integer>{p[i], p[(i + 1) % p.size()]}.contains(q);
            int expected = boundary ? 0 : inside ? 1 : -1;
            assert(contains(p, q) == expected && contains(reversed, q) == expected);
            assert(contains(Polygon<Real>(p.begin(), p.end()), Point<Real>(q)) == expected);
        }
    }
    assert(is_convex(Polygon<Integer>{{0, 0}, {2, 0}, {2, 2}, {1, 2}, {0, 2}}));
    assert(is_convex(Polygon<Integer>{{0, 2}, {2, 2}, {2, 0}, {0, 0}}));
    assert(!is_convex(Polygon<Integer>{{0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}}));

    // 退化した線分の距離と包含。
    Segment<Integer> point{{1, 1}, {1, 1}};
    assert(point.contains({1, 1}) && !point.contains({1, 2}));
    assert(distance(point, {4, 5}) == 5);
    assert(distance(point, Segment<Integer>{{-3, 4}, {5, 4}}) == 3);
    assert(distance(Segment<Integer>{{0, 0}, {4, 0}}, {2, 3}) == 3);
    assert(distance(Segment<Integer>{{0, 0}, {4, 0}}, {7, 4}) == 5);
}

void test_is_simple() {
    using P = Polygon<Integer>;
    assert(!is_simple(P{}) && !is_simple(P{{0, 0}}) && !is_simple(P{{0, 0}, {1, 0}}));
    assert(is_simple(P{{0, 0}, {2, 0}, {0, 2}}) && is_simple(P{{0, 0}, {0, 2}, {2, 0}}));
    assert(is_simple(P{{0, 0}, {1, 0}, {2, 0}, {2, 2}, {0, 2}}));  // 辺上の頂点
    assert(is_simple(P{{0, 0}, {4, 0}, {4, 4}, {2, 1}, {0, 4}}));  // 凹
    assert(!is_simple(P{{0, 0}, {2, 2}, {2, 0}, {0, 2}}));          // 蝶ネクタイ
    assert(!is_simple(P{{0, 0}, {1, 0}, {2, 0}}));                  // 一直線
    assert(!is_simple(P{{0, 0}, {2, 0}, {2, 0}, {0, 2}}));          // 長さ 0 の辺
    assert(!is_simple(P{{0, 0}, {2, 0}, {1, 0}, {1, 2}}));          // 折り返し
    assert(!is_simple(P{{0, 0}, {2, 0}, {1, 1}, {2, 2}, {0, 2}, {1, 1}}));  // 同じ点を 2 回通る
    assert(!is_simple(P{{0, 0}, {4, 0}, {4, 4}, {2, 0}, {0, 4}}));  // 頂点が他の辺上
    assert(!is_simple(P{{0, 0}, {3, 0}, {3, 3}, {0, 3}, {0, 0}}));  // 始点を末尾に重ねる
    Polygon<Real> star;
    for (int i = 0; i < 5; ++i) {
        Real t = 4 * numbers::pi_v<Real> * i / 5;
        star.push_back({cos(t), sin(t)});
    }
    assert(!is_simple(star) && is_convex(star));

    // 交点列で照合する。隣り合う辺は共有する頂点 1 点だけ、隣り合わない辺は共有点なし。
    auto naive = [](const P& p) {
        int n = p.size();
        if (n < 3) return false;
        for (int i = 0; i < n; ++i) {
            if (p[i] == p[(i + 1) % n]) return false;
            for (int j = i + 1; j < n; ++j) {
                auto points = intersection(Segment<Integer>{p[i], p[(i + 1) % n]},
                                           Segment<Integer>{p[j], p[(j + 1) % n]});
                if (j == i + 1 || (i == 0 && j == n - 1)) {
                    Point<Integer> shared = j == i + 1 ? p[j] : p[0];
                    if (points.size() != 1 || !equal(points[0], Point<Real>(shared))) return false;
                } else if (!points.empty()) {
                    return false;
                }
            }
        }
        return true;
    };
    mt19937 rng(31);
    int simple = 0;
    for (int it = 0; it < 30000; ++it) {
        P p(rng() % 8);
        for (auto& x : p) x = {Integer(rng() % 4), Integer(rng() % 4)};
        bool expected = naive(p);
        simple += expected;
        // 始点や向きを変えても結果は同じ。
        for (int s = 0; s < max(1, int(p.size())); ++s) {
            P q = p;
            rotate(q.begin(), q.begin() + (q.empty() ? 0 : s), q.end());
            assert(is_simple(q) == expected);
            reverse(q.begin(), q.end());
            assert(is_simple(q) == expected);
        }
        assert(is_simple(Polygon<Real>(p.begin(), p.end())) == expected);
        for (bool keep : {false, true}) {
            auto hull = convex_hull(p, keep);
            assert(is_simple(hull) == (area2(hull) > 0));
        }
    }
    assert(simple > 1000);  // 単純多角形も十分に含まれる
}

void test() {
    test_integer_geometry();
    test_integer_matches_real();
    test_large_coordinates();
    test_convex_hull();
    test_polygon();
    test_is_simple();
    test_arg_sort();
    test_count_points_in_triangles();
    test_minimum_enclosing_circle();
    test_common_tangents();
    test_circle_segment();
    mt19937 rng(13);
    for (int it = 0; it < 200; ++it) {
        Polygon<Integer> p;
        for (int i = 0; i < 50; ++i) p.push_back({Integer(rng() % 23), Integer(rng() % 23)});
        auto a = convex_hull(p), b = graham_scan(p);
        assert(is_convex(a) && area(a) == area(b));
        Real best = 0;
        for (Point<Integer> x : p) {
            assert(contains(a, x) >= 0);
            for (Point<Integer> y : p) best = max(best, distance(x, y));
        }
        assert(abs(convex_diameter(a) - best) < eps);
    }
    Line<Integer> h({0, 0}, {1, 0}), v({2, -1}, {2, 1});
    Segment<Integer> s{{1, 0}, {4, 0}}, t{{2, 0}, {5, 0}}, u{{3, 2}, {3, -1}};
    assert(equal(intersection(h, v).at(0), {2, 0}));
    assert(intersection(h, s).size() == 2);
    // 直線上の線分は端点を辞書順に返す。
    auto ends = intersection(h, Segment<Integer>{{4, 0}, {1, 0}});
    assert(ends.size() == 2 && equal(ends[0], {1, 0}) && equal(ends[1], {4, 0}));
    assert(intersection(s, t).size() == 2);
    assert(equal(intersection(t, u).at(0), {3, 0}));
    assert(intersection(s, Segment<Integer>{{2, 0}, {2, 0}}).size() == 1);
    Circle<Integer> c({0, 0}, 2);
    assert(intersection(c, h).size() == 2 && intersection(c, v).size() == 1);
    assert(intersection(c, s).size() == 1 && intersection(c, u).empty());
    assert(intersection(c, Circle<Integer>({3, 0}, 2)).size() == 2);
    assert(intersection(c, Circle<Integer>({4, 0}, 2)).size() == 1);
    assert(intersection(c, Circle<Integer>({1, 0}, 1)).size() == 1);
    assert(intersects(c, c) && intersection(c, c).empty());
    Plane<Integer> plane({0, 0, 0}, {1, 0, 0}, {0, 1, 0});
    assert(plane.signed_distance({0, 0, 3}) == 3);
    assert((plane.projection({2, 4, 3}) == Point3D<Real>{2, 4, 0}));
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
