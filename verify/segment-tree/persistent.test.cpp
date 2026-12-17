#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/segment-tree/PersistentArray.hpp"
#include "../../src/segment-tree/PersistentSegmentTree.hpp"
#include "../../src/segment-tree/PersistentLazySegmentTree.hpp"
#include "../../src/segment-tree/BinaryTrie.hpp"
#include "../../src/segment-tree/SqrtTree.hpp"
#include "../../src/monoid/MinCount.hpp"
using namespace std;

int sum_op(int a, int b) {
    return a + b;
}

int zero() {
    return 0;
}

string cat(string a, string b) {
    return a + b;
}

string unit() {
    return {};
}

void test() {
    mt19937 rng(42);
    using M = MinCount<>;
    using Lazy =
        PersistentLazySegmentTree<M::S, M::op, M::e, int, M::mapping, M::composition, M::id>;
    constexpr int n = 23;
    vector<Lazy> lazy{Lazy(vector<M::S>(n, {0, 1}))};
    vector<PersistentArray<int>> arr{PersistentArray<int>(n)};
    vector<persistent_segtree<int, sum_op, zero>> seg{persistent_segtree<int, sum_op, zero>(n)};
    vector<vector<int>> versions(1, vector<int>(n));
    for (int i = 1; i <= 300; ++i) {
        int j = rng() % i, p = rng() % n, x = int(rng() % 50) - 25;
        int l = rng() % n, r = l + 1 + rng() % (n - l);
        auto v = versions[j];
        auto a = arr[j];
        auto s = seg[j];
        auto t = lazy[j];
        if (i % 2) {
            v[p] = x;
            a = a.set(p, x);
            s = s.set(p, x);
            t = t.set(p, {x, 1});
        } else {
            t = t.apply(l, r, x);
            for (int k = l; k < r; ++k) {
                v[k] += x;
                a = a.set(k, v[k]);
                s = s.set(k, v[k]);
            }
        }
        versions.push_back(v);
        arr.push_back(a);
        seg.push_back(s);
        lazy.push_back(t);
        for (int k = 0; k < n; ++k) assert(t.get(k).min == v[k] && a.get(k) == v[k]);
        assert(s.prod(l, r) == accumulate(v.begin() + l, v.begin() + r, 0));
        int mn = *min_element(v.begin() + l, v.begin() + r);
        assert(t.prod(l, r).min == mn &&
               t.prod(l, r).count == count(v.begin() + l, v.begin() + r, mn));
    }
    vector<string> words(300);
    for (auto& x : words) x = char('a' + rng() % 26);
    SqrtTree<string, cat, unit> tree(words);
    for (int i = 0; i < 300; ++i) {
        string s;
        for (int j = i; j < 300; ++j) {
            s += words[j];
            assert(tree.prod(i, j + 1) == s);
        }
    }
    BinaryTrie<int, 8> trie;
    vector<int> v;
    for (int i = 0; i < 1000; ++i) {
        int x = rng() % 256;
        if (v.empty() || rng() % 3 == 0) {
            v.push_back(x);
            trie.insert(x);
        } else if (rng() % 2) {
            trie.erase(v.back());
            v.pop_back();
        } else {
            trie.xor_all(x);
            for (int& y : v) y ^= x;
        }
        sort(v.begin(), v.end());
        assert(trie.lower_bound(x) == lower_bound(v.begin(), v.end(), x) - v.begin());
        assert(trie.upper_bound(x) == upper_bound(v.begin(), v.end(), x) - v.begin());
        if (!v.empty()) {
            int best = 0;
            for (int y : v) best = max(best, x ^ y);
            assert(trie.max_xor(x) == best);
        }
    }
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
