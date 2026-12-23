#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/data-structure/SubsetSum.hpp"
using namespace std;

// 1 個追加するたびに、全ての和の可否と復元を bitset の DP と照合する。
void check(const vector<int>& a) {
    SubsetSum s;
    bitset<4096> dp;
    dp[0] = 1;
    int total = 0;
    assert(s.size() == 0 && s.sum() == 0 && s.contains(0) && s.restore(0).empty());
    for (int i = 0; i < int(a.size()); ++i) {
        s.add(a[i]);
        dp |= dp << a[i];
        total += a[i];
        assert(s.size() == i + 1 && s.sum() == total && total < 4096);
        for (int x = 0; x <= total; ++x) {
            assert(s.contains(x) == dp[x]);
            if (!dp[x]) continue;
            auto ids = s.restore(x);
            int sum = 0;
            for (int j = 0; j < int(ids.size()); ++j) {
                assert(0 <= ids[j] && ids[j] <= i && (j == 0 || ids[j - 1] < ids[j]));
                sum += a[ids[j]];
            }
            assert(sum == x);
        }
    }
    assert(!s.contains(-1) && !s.contains(total + 1) && !s.contains(1LL << 32));
}

void test_small() {
    // 長さ 5 以下、値 0 以上 5 以下の全ての列。順序と 0 の位置も網羅する。
    for (int n = 0; n <= 5; ++n) {
        vector<int> a(n);
        while (true) {
            check(a);
            int i = 0;
            while (i < n && a[i] == 5) a[i++] = 0;
            if (i == n) break;
            ++a[i];
        }
    }
}

void test_random() {
    mt19937 rng(37);
    for (int it = 0; it < 1000; ++it) {
        int n = rng() % 20, g = 1 + rng() % 4;
        int hi = array{1, 3, 10, 45}[rng() % 4];
        vector<int> a(n);
        // 公約数を持つ列に少数の例外を混ぜ、隙間の多い部分和も作る。
        for (int& x : a) x = rng() % (hi + 1) * (rng() % 5 ? g : 1);
        if (it % 4 == 1) sort(a.begin(), a.end());
        if (it % 4 == 2) sort(a.rbegin(), a.rend());
        check(a);
    }
    vector<int> powers;
    for (int i = 0; i < 11; ++i) powers.push_back(1 << i);
    check(powers);
    reverse(powers.begin(), powers.end());
    check(powers);
}

void test_large() {
    // S = 2 * 10^7。O(NS) では終わらない個数の要素を追加する。
    SubsetSum ones;
    for (int i = 0; i < 200000; ++i) ones.add(i % 2 ? 1 : 199);
    assert(ones.sum() == 20000000);
    for (int x = 0; x <= ones.sum(); x += 9973) {
        // 199 を k 個使うと、残りは 1 を 0 個以上 100000 個以下で作れる。
        assert(ones.contains(x));
    }
    auto ids = ones.restore(12345678);
    long long sum = 0;
    for (int i : ids) sum += i % 2 ? 1 : 199;
    assert(sum == 12345678);
}

int main() {
    test_small();
    test_random();
    test_large();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
