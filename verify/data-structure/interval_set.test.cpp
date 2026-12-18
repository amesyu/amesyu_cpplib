#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/data-structure/IntervalSet.hpp"

void test() {
    IntervalSet<> wide;
    assert(wide.add(LLONG_MIN, LLONG_MAX) == ULLONG_MAX);
    assert(wide.covered() == ULLONG_MAX && !wide.next(LLONG_MAX));
    assert(!wide.prev(LLONG_MIN) && wide.prev(LLONG_MAX) == LLONG_MAX - 1);
    assert(wide.erase(-1, 1) == 2 && wide.size() == 2);
    assert(wide.prev(1) == -2 && wide.next(-2) == 1);
    assert(wide.insert(-1, 1) == 2 && wide.size() == 1);
    assert(wide.erase(LLONG_MIN, LLONG_MAX) == ULLONG_MAX && wide.empty());

    IntervalSet<int> s;
    std::set<int> points;
    std::mt19937 rng(123);
    for (int q = 0; q < 5000; ++q) {
        int l = int(rng() % 101) - 50, r = l + int(rng() % 12);
        unsigned delta = 0;
        if (rng() % 2) {
            for (int x = l; x < r; ++x) delta += points.insert(x).second;
            assert(s.add(l, r) == delta);
        } else {
            for (int x = l; x < r; ++x) delta += points.erase(x);
            assert(s.erase(l, r) == delta);
        }
        std::vector<std::pair<int, int>> ranges;
        for (int x : points) {
            if (!ranges.empty() && ranges.back().second == x) ++ranges.back().second;
            else ranges.emplace_back(x, x + 1);
        }
        assert(s.size() == int(ranges.size()) && s.covered() == points.size());
        for (int i = 0; i < s.size(); ++i) assert(s.kth(i) == ranges[i]);
        for (int x : {l, r, int(rng() % 121) - 55}) {
            assert(s.contains(x) == points.contains(x));
            int k = s.index(x);
            if (points.contains(x)) {
                assert(0 <= k && k < s.size() && s.get(x) == ranges[k]);
                assert(ranges[k].first <= x && x < ranges[k].second);
            } else {
                assert(!s.get(x) && k == -1);
            }
            auto a = points.lower_bound(x), b = points.upper_bound(x);
            assert(a == points.begin() ? !s.prev(x) : s.prev(x) == *std::prev(a));
            assert(b == points.end() ? !s.next(x) : s.next(x) == *b);
        }
    }
}

int main() {
    test();
    long long a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
