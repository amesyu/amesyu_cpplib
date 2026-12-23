#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/binary-search/BinarySearch.hpp"
#include "../../src/binary-search/GoldenSectionSearch.hpp"
#include "../../src/binary-search/LowerUpperBound.hpp"
#include "../../src/binary-search/TernarySearch.hpp"
#include "../../src/technique/Doubling.hpp"
#include "../../src/monoid/Sum.hpp"
#include "../../src/technique/TwoPointers.hpp"
#include "../../src/technique/SlidingWindow.hpp"
#include "../../src/technique/InclusionExclusion.hpp"
#include "../../src/technique/Inversion.hpp"
#include "../../src/technique/LIS.hpp"
#include "../../src/random/GraphGenerator.hpp"
using namespace std;

template<class T>
concept HasBinarySearch = requires(T value) { ::binary_search(value, value, std::identity{}); };
template<class T>
concept HasMaxRight = requires(T value) { ::max_right(value, value, std::identity{}); };
static_assert(HasBinarySearch<int> && !HasBinarySearch<bool>);
static_assert(HasMaxRight<int> && !HasMaxRight<bool>);

void test_sequences() {
    mt19937 random(2026);
    assert(inversion("baba") == 3 && lis("abba", false).size() == 3);
    char buffer[] = "abba\0z";
    char* text = buffer;
    const char* view = buffer;
    assert(inversion(buffer) == 2 && inversion(text) == 2 && inversion(view) == 2);
    assert(lis(buffer).size() == 2 && lis(text, false).size() == 3 && lis(view).size() == 2);
    for (int trial = 0; trial < 500; ++trial) {
        int size = random() % 50;
        vector<int> values(size);
        for (int& value : values) value = int(random() % 11) - 5;
        long long count = 0;
        for (int left = 0; left < size; ++left)
            for (int right = left + 1; right < size; ++right)
                count += values[left] > values[right];
        assert(inversion(values) == count);
        for (bool strict : {true, false}) {
            auto increasing = [&](int left, int right) {
                return strict ? values[left] < values[right] : values[left] <= values[right];
            };
            vector<int> lengths(size, 1);
            int best = 0;
            for (int right = 0; right < size; ++right) {
                for (int left = 0; left < right; ++left)
                    if (increasing(left, right)) lengths[right] = max(lengths[right], lengths[left] + 1);
                best = max(best, lengths[right]);
            }
            auto indices = lis(values, strict);
            assert(int(indices.size()) == best);
            int previous = -1;
            for (int index : indices) {
                assert(previous < index && index < size);
                assert(previous < 0 || increasing(previous, index));
                previous = index;
            }
        }
    }
    vector<int> descending(100000);
    iota(descending.rbegin(), descending.rend(), 0);
    assert(inversion(descending) == 4999950000LL);
}

void test() {
    assert(binary_search(INT_MIN, INT_MAX, [](int x) { return x < 42; }) == 41);
    assert(max_right(0, 100, [](int x) { return x * x <= 50; }) == 7);
    auto f = [](auto x) { return (x - 3) * (x - 3); };
    assert(ternary_search(-10, 10, f) == 3);
    assert(abs(golden_section_search(-5., 5., f) - 3) < 1e-8);
    vector<int> a{1, 2, 2, 4};
    assert(lower_bound_index(a, 2) == 1 && upper_bound_index(a, 2) == 3);
    assert((sliding_window(a, 2) == vector<int>{1, 2, 2}));
    int sum = 0;
    auto r = two_pointers(
        4, [&](int i) { sum += a[i]; }, [&](int i) { sum -= a[i]; },
        [&](int i) { return sum + a[i] <= 3; });
    assert((r == vector<int>{2, 2, 3, 3}));
    assert(inclusion_exclusion(2, [](auto mask) { return mask == 3 ? 2 : 5; }) == 8);
    Doubling<monoid::Sum<int>> d({1, 2, 0}, {1, 2, 3}, 8);
    assert((d.jump(0, 8) == pair{2, 15}));
    // 比較するのは範囲を絞る前の値。uniform(0, 100) の結果は偶然一致し得る。
    RandomGenerator first, second;
    assert(first() != second());
    assert(TreeGenerator{}.random(10).size() == 9);
    assert(GraphGenerator{}.random(10, 15).size() == 15);
    assert(TreeGenerator(42).random(10) == TreeGenerator(42).random(10));
    assert(GraphGenerator(23).random(10, 15) == GraphGenerator(23).random(10, 15));

    GraphGenerator g(23);
    TreeGenerator t(42);
    for (int n = 3; n < 50; ++n) {
        auto check = [&](auto edges, int m) {
            set<pair<int, int>> seen;
            for (auto [u, v] : edges) {
                assert(0 <= u && u < n && 0 <= v && v < n && u != v);
                seen.insert(minmax(u, v));
            }
            assert(int(seen.size()) == m);
        };
        check(g.planar(n, 3 * n - 6), 3 * n - 6);
        check(g.dag(n, n), n);
        check(g.tree(n), n - 1);
        check(g.bipartite(1, n - 1, n - 1), n - 1);
        check(t.star(n), n - 1);
        check(t.path(n), n - 1);
        check(t.complete(n), n - 1);
        check(t.caterpillar(n, n / 2), n - 1);
    }
    // 小さいシードで初期化した直後の値が区間の下限に偏らないことを確認する。
    bitset<100> first_values;
    for (int seed = 1; seed <= 10000; ++seed) {
        RandomGenerator a(seed), b(seed);
        int x = a.uniform(0, 100);
        assert(x == b.uniform(0, 100));
        first_values.set(x);
    }
    assert(first_values.all());

    RandomGenerator rng(7);
    array<int, 3> seen_char{}, seen_bool{};
    for (int i = 0; i < 300; ++i) {
        char c = rng.uniform('a', 'd');
        assert('a' <= c && c < 'd');
        ++seen_char[c - 'a'];
        ++seen_bool[rng.uniform(false, true)];
        auto u = rng.uniform<unsigned char>(250, 255);
        assert(250 <= u && u < 255);
        auto x = rng.uniform(LLONG_MIN, LLONG_MAX);
        assert(x < LLONG_MAX);
    }
    assert(*min_element(seen_char.begin(), seen_char.end()) > 0 && seen_bool[0] == 300);
}

int main() {
    test_sequences();
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
