#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/data-structure/RollbackMo.hpp"
using namespace std;

// 区間内の 値 × 出現回数 の最大値 (削除が難しい例) と, 左右で異なる処理 (区間の文字列) を確かめる.
void test() {
    mt19937 rng(1);
    for (int it = 0; it < 300; ++it) {
        int n = rng() % 60, q = rng() % 80 + 1, m = rng() % 6 + 1;
        vector<long long> a(n);
        for (auto& x : a) x = rng() % m;
        RollbackMo mo(n);
        vector<pair<int, int>> qs;
        for (int i = 0; i < q; ++i) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) swap(l, r);
            assert(mo.add(l, r) == i);
            qs.emplace_back(l, r);
        }
        vector<long long> cnt(m), ans(q, -1);
        long long best = 0;
        vector<pair<int, long long>> history;
        long long saved_best = 0;
        size_t saved_size = 0;
        auto add = [&](int i) {
            history.emplace_back(int(a[i]), cnt[a[i]]);
            best = max(best, ++cnt[a[i]] * a[i]);
        };
        mo.run(add, [&] { fill(cnt.begin(), cnt.end(), 0), best = 0, history.clear(); },
               [&] { saved_best = best, saved_size = history.size(); },
               [&] {
                   while (history.size() > saved_size) {
                       cnt[history.back().first] = history.back().second;
                       history.pop_back();
                   }
                   best = saved_best;
               },
               [&](int id) { ans[id] = best; });
        string s;
        for (auto x : a) s += char('a' + x);
        deque<char> cur, snap;
        vector<string> seen(q);
        mo.run([&](int i) { cur.push_front(s[i]); }, [&](int i) { cur.push_back(s[i]); },
               [&] { cur.clear(); }, [&] { snap = cur; }, [&] { cur = snap; },
               [&](int id) { seen[id] = string(cur.begin(), cur.end()); });
        for (int i = 0; i < q; ++i) {
            auto [l, r] = qs[i];
            vector<long long> c(m);
            long long expect = 0;
            for (int j = l; j < r; ++j) expect = max(expect, ++c[a[j]] * a[j]);
            assert(ans[i] == expect && seen[i] == s.substr(l, r - l));
        }
    }
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
