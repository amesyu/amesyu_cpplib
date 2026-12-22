#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../data-structure/HashMap.hpp"

/**
 * @brief OfflineDynamicConnectivity
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/graph/OfflineDynamicConnectivity.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
class OfflineDynamicConnectivity {
    using Key = std::uint64_t;
    struct Active { int start, count; };
    struct Edge { int u, v; };
    struct Interval { int l, r; Edge edge; };
    struct Add { int time, v; long long delta; };
    enum Kind { Same, Size, Components, Sum };
    struct Query { Kind kind; int u, v; };

    int n;
    std::vector<long long> initial;
    HashMap<Key, Active> active;
    std::vector<Interval> intervals;
    std::vector<Add> adds;
    std::vector<Query> queries;
    bool need_sum = false;

    void check(int v) const { assert(0 <= v && v < n); }
    static Key key(int u, int v) { return (Key(u) << 32) | unsigned(v); }
    int time() const { return int(queries.size()); }
    int query(Kind kind, int u = 0, int v = 0) {
        queries.push_back({kind, u, v});
        return time() - 1;
    }

    // 答えを求める時点だけを葉にし、各節点の辺を連続して配置する。
    template <class F> void distribute(int base, F emit) const {
        auto range = [&](int l, int r, Edge e) {
            if (l == r) return;
            if (r == time()) r = base;
            for (l += base, r += base; l < r; l >>= 1, r >>= 1) {
                if (l & 1) emit(l++, e);
                if (r & 1) emit(--r, e);
            }
        };
        for (auto [l, r, e] : intervals) range(l, r, e);
        if (active.empty()) return;
        for (const auto& [k, a] : active)
            range(a.start, time(), {int(k >> 32), int(unsigned(k))});
    }

    template <bool WithSum> std::vector<long long> solve() const {
        int q = time(), base = std::bit_ceil(unsigned(q));
        std::vector<int> offset(2 * base + 1);
        distribute(base, [&](int k, Edge) { ++offset[k]; });
        std::partial_sum(offset.begin(), offset.end(), offset.begin());
        std::vector<Edge> edges(offset.back());
        // 末尾から詰めると offset[k] が各節点の先頭に戻る。
        distribute(base, [&](int k, Edge e) { edges[--offset[k]] = e; });

        std::vector<long long> ans(q), sum;
        if constexpr (WithSum) {
            sum = initial;
            sum.resize(n);
        }
        int next_add = 0;
        std::vector<int> parent(n, -1);
        struct Undo { int child, old_size; };
        std::vector<Undo> history;
        history.reserve(std::min(n, int(edges.size())));
        auto root = [&](int x) {
            while (parent[x] >= 0) x = parent[x];
            return x;
        };
        auto dfs = [&](auto&& self, int k, int l, int r) -> void {
            int saved = int(history.size());
            for (int j = offset[k]; j < offset[k + 1]; ++j) {
                int a = root(edges[j].u), b = root(edges[j].v);
                if (a == b) continue;
                if (parent[a] > parent[b]) std::swap(a, b);
                history.push_back({b, parent[b]});
                parent[a] += parent[b];
                parent[b] = a;
                if constexpr (WithSum) sum[a] += sum[b];
            }
            if (k < base) {
                int m = (l + r) / 2;
                self(self, 2 * k, l, m);
                if (m < q) self(self, 2 * k + 1, m, r);
            } else {
                if constexpr (WithSum) {
                    // 葉を時刻順に訪問する。加算は祖先すべてに反映し、巻き戻さない。
                    while (next_add < int(adds.size()) && adds[next_add].time == l) {
                        auto [t, v, delta] = adds[next_add++];
                        for (; v >= 0; v = parent[v]) sum[v] += delta;
                    }
                }
                auto [kind, u, v] = queries[l];
                switch (kind) {
                    case Same: ans[l] = root(u) == root(v); break;
                    case Size: ans[l] = -parent[root(u)]; break;
                    case Components: ans[l] = n - int(history.size()); break;
                    case Sum:
                        if constexpr (WithSum) ans[l] = sum[root(u)];
                        break;
                }
            }
            // b が結合中に受けた加算も含め、現在の部分木和を引いて分離する。
            while (int(history.size()) > saved) {
                auto [b, old_size] = history.back();
                history.pop_back();
                int a = parent[b];
                parent[a] -= old_size;
                parent[b] = old_size;
                if constexpr (WithSum) sum[a] -= sum[b];
            }
        };
        dfs(dfs, 1, 0, base);
        return ans;
    }

  public:
    explicit OfflineDynamicConnectivity(int n) : n(n) { assert(n >= 0); }
    explicit OfflineDynamicConnectivity(std::vector<long long> a)
        : n(int(a.size())), initial(std::move(a)) {}

    void link(int u, int v) {
        check(u);
        check(v);
        if (u == v) return;
        if (u > v) std::swap(u, v);
        auto& a = active[key(u, v)];
        if (a.count++ == 0) a.start = time();
    }
    void cut(int u, int v) {
        check(u);
        check(v);
        if (u > v) std::swap(u, v);
        Key k = key(u, v);
        auto it = active.find(k);
        if (it == active.end() || --it->second.count) return;
        int l = it->second.start;
        if (l < time()) intervals.push_back({l, time(), {u, v}});
        active.erase(k);
    }
    void add(int v, long long delta) {
        check(v);
        adds.push_back({time(), v, delta});
    }
    int same(int u, int v) {
        check(u);
        check(v);
        return query(Same, u, v);
    }
    int size(int v) {
        check(v);
        return query(Size, v);
    }
    int components() { return query(Components); }
    int component_sum(int v) {
        check(v);
        need_sum = true;
        return query(Sum, v);
    }
    std::vector<long long> run() const {
        if (queries.empty()) return {};
        return need_sum ? solve<true>() : solve<false>();
    }
};
