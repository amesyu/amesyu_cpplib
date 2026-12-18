#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include <cassert>
#include "../../src/template/template.hpp"

void test() {
    auto collect = [](auto f) { vector<i64> v; f(v); return v; };
    assert(collect([](auto& v) { rep(i, 4) v.push_back(i); }) == (vector<i64>{0, 1, 2, 3}));
    assert(collect([](auto& v) { rep(i, 0) v.push_back(i); }).empty());
    assert(collect([](auto& v) { rep(i, 2, 5) v.push_back(i); }) == (vector<i64>{2, 3, 4}));
    assert(collect([](auto& v) { rep(i, 5, 2) v.push_back(i); }).empty());
    assert(collect([](auto& v) { rep(i, 1, 8, 3) v.push_back(i); }) == (vector<i64>{1, 4, 7}));
    assert(collect([](auto& v) { rep(i, 1, 7, 3) v.push_back(i); }) == (vector<i64>{1, 4}));
    assert(collect([](auto& v) { rep(i, 4, -1, -1) v.push_back(i); }) == (vector<i64>{4, 3, 2, 1, 0}));
    assert(collect([](auto& v) { rep(i, 10, 3, -3) v.push_back(i); }) == (vector<i64>{10, 7, 4}));
    assert(collect([](auto& v) { rep(i, 2, 5, -1) v.push_back(i); }).empty());
    // 端点は 1 回だけ評価する. 入れ子でも名前が衝突しない.
    int calls = 0;
    auto n = [&] { ++calls; return 3; };
    i64 sum = 0;
    rep(i, n()) rep(j, i, n(), 1) sum += j;
    assert(sum == 0 + 1 + 2 + 1 + 2 + 2 && calls == 4);
    i64 x = 5;
    assert(chmin(x, 3) && x == 3 && !chmin(x, 3) && chmax(x, 7) && x == 7 && !chmax(x, 7));
    ostringstream os;
    os << vector<int>{1, 2, 3} << ' ' << pair<int, int>{4, 5};
    assert(os.str() == "1 2 3 (4, 5)");
}

int main() {
    test();
    i64 a, b;
    cin >> a >> b;
    out(a + b);
}
