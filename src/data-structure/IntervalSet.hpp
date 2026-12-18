#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

/**
 * @brief Interval Set (整数の半開区間の和集合、順位・前後の値)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/IntervalSet.hpp
 * @date 2026-12-18 23:15 (JST)
 * @commit f713eb2
 */
template <std::integral T = long long>
    requires (!std::same_as<T, bool>)
struct IntervalSet {
    using Interval = std::pair<T, T>;
    using Count = std::make_unsigned_t<T>;

    int size() const { return int(ranges.size()); }
    bool empty() const { return ranges.empty(); }
    Count covered() const { return total; }

    std::optional<Interval> get(T x) const {
        auto it = ranges.upper_bound(x);
        if (it == ranges.begin()) return std::nullopt;
        --it;
        if (x >= it->second) return std::nullopt;
        return Interval{it->first, it->second};
    }

    bool contains(T x) const { return get(x).has_value(); }

    // x を含む区間の番号。区間は左端順、0 始まり。
    int index(T x) const {
        auto range = get(x);
        return range ? int(ranges.order_of_key(range->first)) : -1;
    }

    Interval kth(int k) const {
        assert(0 <= k && k < size());
        auto it = ranges.find_by_order(k);
        return {it->first, it->second};
    }

    std::optional<T> prev(T x) const {
        auto it = ranges.lower_bound(x);
        if (it == ranges.begin()) return std::nullopt;
        --it;
        return std::min(x, it->second) - 1;
    }

    std::optional<T> next(T x) const {
        auto it = ranges.upper_bound(x);
        if (it != ranges.begin()) {
            T r = std::prev(it)->second;
            if (x < r && x + 1 < r) return x + 1;
        }
        if (it == ranges.end()) return std::nullopt;
        return it->first;
    }

    // 隣接区間も結合し、新たに含まれた整数の個数を返す。
    Count add(T l, T r) {
        assert(l <= r);
        if (l == r) return 0;
        auto it = ranges.lower_bound(l);
        if (it != ranges.begin() && std::prev(it)->second >= l) --it;
        Count old = 0;
        while (it != ranges.end() && it->first <= r) {
            l = std::min(l, it->first);
            r = std::max(r, it->second);
            old += length(it->first, it->second);
            it = ranges.erase(it);
        }
        ranges.insert({l, r});
        Count delta = length(l, r) - old;
        total += delta;
        return delta;
    }

    Count insert(T l, T r) { return add(l, r); }

    // [l,r) を除き、含まれなくなった整数の個数を返す。
    Count erase(T l, T r) {
        assert(l <= r);
        if (l == r) return 0;
        auto it = ranges.lower_bound(l);
        if (it != ranges.begin() && std::prev(it)->second > l) --it;
        Count delta = 0;
        while (it != ranges.end() && it->first < r) {
            T a = it->first, b = it->second;
            it = ranges.erase(it);
            delta += length(std::max(a, l), std::min(b, r));
            if (a < l) ranges.insert({a, l});
            if (r < b) ranges.insert({r, b});
        }
        total -= delta;
        return delta;
    }

  private:
    // 符号付き整数の両端をまたぐ区間も、差は符号なしの型で表せる。
    static Count length(T l, T r) { return Count(r) - Count(l); }

    __gnu_pbds::tree<T, T, std::less<T>, __gnu_pbds::rb_tree_tag,
                     __gnu_pbds::tree_order_statistics_node_update> ranges;
    Count total = 0;
};
