#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/data-structure/RangeMexQuery.hpp"
#include "../../src/data-structure/WaveletMatrix.hpp"
#include "../../src/data-structure/MoAlgorithm.hpp"
#include "../../src/data-structure/CumulativeSum2D.hpp"
#include "../../src/data-structure/MonotonicStack.hpp"
#include "../../src/data-structure/LiChaoTree.hpp"
#include "../../src/data-structure/ConvexHullTrick.hpp"
using namespace std;

void test() {
    mt19937 rng(43);
    for (int n = 0; n <= 45; ++n) {
        vector<int> a(n);
        BitVector bv(n);
        for (int i = 0; i < n; ++i) {
            a[i] = int(rng() % 12) - 3;
            bv.set(i, a[i] < 0);
        }
        bv.build();
        int k = 0;
        for (int i = 0; i < n; ++i)
            if (a[i] < 0) assert(bv.select(k++) == i);
        assert(bv.select(k) == n);
        WaveletMatrix<int> wm(a);
        RangeMexQuery mex(a);
        MoAlgorithm mo(n);
        vector<int> expected, sums;
        for (int l = 0; l <= n; ++l)
            for (int r = l; r <= n; ++r) {
                vector<int> b(a.begin() + l, a.begin() + r);
                sort(b.begin(), b.end());
                if (l < r) {
                    int i = rng() % (r - l);
                    assert(wm.kth_smallest(l, r, i) == b[i]);
                }
                assert(wm.range_freq(l, r, -1, 4) ==
                       lower_bound(b.begin(), b.end(), 4) - lower_bound(b.begin(), b.end(), -1));
                mex.add(l, r);
                mo.add(l, r);
                sums.push_back(accumulate(b.begin(), b.end(), 0));
                int x = 0;
                while (std::binary_search(b.begin(), b.end(), x)) ++x;
                expected.push_back(x);
            }
        assert(mex.run() == expected);
        int sum = 0;
        mo.run([&](int i) { sum += a[i]; }, [&](int i) { sum -= a[i]; },
               [&](int i) { assert(sum == sums[i]); });
    }
    CumulativeSum2D<> cs(vector<vector<int>>{{1, 2}, {3, 4}});
    assert(cs.prod(0, 1, 2, 2) == 6);
    assert((monotonic_stack(vector<int>{1, 2, 2, 0})[1] == pair{0, 3}));
    vector<long long> xs(101);
    iota(xs.begin(), xs.end(), -50);
    ConvexHullTrick<> cht;
    LiChaoTree<> lc(xs);
    vector<long long> best(101, LLONG_MAX);
    for (int i = 100; i >= 0; --i) {
        int a = i / 2, b = int(rng() % 400) - 200;
        cht.add_line(a, b);
        lc.add_line(a, b);
        for (auto x : xs) {
            auto& y = best[x + 50];
            y = min(y, a * x + b);
            assert(cht.query(x) == y && lc.query(x) == y);
        }
    }
    lc.add_segment(-15, 20, 0, -10000);
    for (auto x : xs) {
        assert(cht.query_monotone(x) == best[x + 50]);
        assert(lc.query(x) == (-15 <= x && x < 20 ? -10000 : best[x + 50]));
    }
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
