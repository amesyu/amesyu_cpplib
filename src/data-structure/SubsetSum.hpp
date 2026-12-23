#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief SubsetSum
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/SubsetSum.hpp
 * @date 2026-12-23 17:40 (JST)
 * @commit ab1949e
 * @see https://codeforces.com/blog/entry/160077
 */
struct SubsetSum {
public:
    SubsetSum() : first(1, 0), bits(1, 1), diff(1, 0) {}

    int size() const { return a.size(); }
    int sum() const { return total; }

    void add(int x) {
        assert(0 <= x && x <= 1000000000 - total);
        a.push_back(x);
        // 0 は部分和を変えないので、直前の要素と diff をそのまま残す。
        if (x == 0) return;
        int id = a.size();
        total += x;
        first.resize(total + 1, -1);
        bits.resize(total / 64 + 1);
        next.clear();
        // 新しい部分和を公差 prev の等差数列に分ける。初項は直前の diff の元 p から
        // p + prev または total - p と表せるので、この 2 つだけを調べればよい。
        auto extend = [&](int s) {
            while (x <= s && s <= total && !get(s) && get(s - x) && first[s] == -1) {
                first[s] = id;
                next.push_back(s);
                s += prev;
            }
        };
        for (int p : diff) {
            extend(p + prev);
            extend(total - p);
        }
        for (int s : next) bits[s >> 6] |= 1ULL << (s & 63);
        std::swap(diff, next);
        prev = x;
    }

    bool contains(long long s) const { return 0 <= s && s <= total && get(s); }

    // 和が s になる要素の添字を昇順に返す。
    std::vector<int> restore(int s) const {
        assert(contains(s));
        std::vector<int> ids;
        // s - a[first[s] - 1] はそれより前の要素だけで作れるので、添字は狭義に減る。
        for (; s > 0; s -= a[ids.back()]) ids.push_back(first[s] - 1);
        std::reverse(ids.begin(), ids.end());
        return ids;
    }

private:
    std::vector<int> a;
    // first[s] : s を初めて作れたときの要素数 (作れなければ -1)
    std::vector<int> first;
    // 作れる和の集合。追加の途中は x を加える前の集合を表す。first を直接調べるよりキャッシュに載りやすい。
    std::vector<unsigned long long> bits;
    // diff : 直前の正の要素 prev を加えて初めて作れた部分和
    std::vector<int> diff, next;
    int prev = 0, total = 0;

    bool get(int s) const { return bits[s >> 6] >> (s & 63) & 1; }
};
