#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/segment-tree/BinaryTrie.hpp"
using namespace std;

void test() {
    using U = unsigned long long;
    BinaryTrie<U> full;
    full.insert(0, 10);
    full.xor_all(ULLONG_MAX);
    assert(full.count(ULLONG_MAX) == 10 && full.upper_bound(ULLONG_MAX) == 10);
    full.erase(ULLONG_MAX, 10);
    assert(full.empty());
    full.insert(1ULL << 63);
    assert(full.contains(1ULL << 63) && full.min_xor() == (1ULL << 63));

    BinaryTrie<int, 8> trie;
    vector<int> a;
    mt19937 rng(49);
    for (int i = 0; i < 3000; ++i) {
        int x = rng() % 256, bias = rng() % 256;
        if (a.empty() || (a.size() < 80 && rng() % 2)) {
            int n = 1 + rng() % 3;
            trie.insert(x, n);
            a.insert(a.end(), n, x);
        } else if (rng() % 2) {
            int v = a[rng() % a.size()];
            trie.erase(v, count(a.begin(), a.end(), v));
            erase(a, v);
        } else {
            trie.xor_all(x);
            for (int& y : a) y ^= x;
        }
        assert(trie.size() == int(a.size()) && trie.count(x) == count(a.begin(), a.end(), x));
        vector<int> sorted = a;
        for (int& y : sorted) y ^= bias;
        sort(sorted.begin(), sorted.end());
        assert(trie.lower_bound(x, bias) ==
               lower_bound(sorted.begin(), sorted.end(), x) - sorted.begin());
        assert(trie.upper_bound(x, bias) ==
               upper_bound(sorted.begin(), sorted.end(), x) - sorted.begin());
        if (a.empty()) continue;
        int k = rng() % a.size();
        assert(trie.min_xor(bias) == sorted.front() && trie.max_xor(bias) == sorted.back());
        assert(trie.kth_smallest(k, bias) == sorted[k]);
        assert(trie.kth_largest(k, bias) == sorted[a.size() - 1 - k]);
    }
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
