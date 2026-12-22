#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "SCC.hpp"

/**
 * @brief PRandR
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/graph/PRandR.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 * @note 到達不能なら inf, 負閉路を経由できるなら -inf
 */
template <class T>
std::vector<std::vector<T>> pruned_report_and_run(
    const WeightedGraph<T>& g,
    std::type_identity_t<T> inf = std::numeric_limits<T>::has_infinity
                                      ? std::numeric_limits<T>::infinity()
                                      : std::numeric_limits<T>::max()) {
    static_assert(std::is_signed_v<T>);
    assert(inf > 0);
    using Wide = std::conditional_t<std::is_integral_v<T>, __int128_t, long double>;
    const int n = g.size();
    std::vector<Wide> potential(n);
    std::vector<bool> bad(n);
    bool negative = false;
    for (int s = 0; s < n; ++s)
        for (auto [v, w] : g[s]) negative |= w < 0;

    if (negative) {
        // SCC をトポロジカル順に処理し、負閉路のある成分を除いて Johnson のポテンシャルを求める。
        Graph graph(n);
        for (int s = 0; s < n; ++s)
            for (auto [v, w] : g[s]) graph.add_directed_edge(s, v);
        std::vector<int> comp, order;
        int k = StronglyConnectedComponents(graph, comp, order);
        std::vector<std::vector<int>> groups(k);
        for (int s = 0; s < n; ++s) groups[comp[s]].push_back(s);
        for (const auto& group : groups) {
            bool changed = false;
            for (int i = 0; i < (int)group.size(); ++i) {
                changed = false;
                for (int u : group) {
                    for (auto [v, w] : g[u]) {
                        if (comp[u] == comp[v] && potential[u] + w < potential[v]) {
                            potential[v] = potential[u] + w;
                            changed = true;
                        }
                    }
                }
                if (!changed) break;
            }
            if (changed) {
                for (int u : group) bad[u] = true;
                continue;
            }
            for (int u : group)
                for (auto [v, w] : g[u])
                    if (comp[u] != comp[v]) potential[v] = std::min(potential[v], potential[u] + w);
        }
    }

    struct Path {
        Wide cost = 0;
        int hops = -1, first = -1, pred = -1;
        bool settled = false;
    };
    struct Key {
        Wide cost;
        int hops, vertex;
        auto operator<=>(const Key&) const = default;
    };
    std::vector path(n, std::vector<Path>(n));
    std::vector<std::vector<int>> order(n), cursor(n);
    std::vector<std::vector<Key>> candidates(n);
    // head[x][u] から、確定経路 s -> u -> ... -> x を持つ始点 s を列挙する。
    std::vector head(n, std::vector<int>(n, -1)), next = head;

    auto settle = [&](int s, int x) {
        auto& p = path[s][x];
        p.settled = true;
        order[s].push_back(x);
        if (s != x) next[x][s] = std::exchange(head[x][p.first], s);
        for (auto [v, w] : g[x]) {
            auto& q = path[s][v];
            if (bad[v] || q.settled) continue;
            Wide cost = p.cost + w;
            if (q.hops < 0 || std::tuple(cost, p.hops + 1, x) < std::tie(q.cost, q.hops, q.pred))
                q = {cost, p.hops + 1, s == x ? v : p.first, x};
        }
        auto& h = candidates[s];
        while (!h.empty() && path[s][h.back().vertex].settled) h.pop_back();
    };
    for (int s = 0; s < n; ++s) {
        if (bad[s]) continue;
        cursor[s].resize(g[s].size());
        path[s][s].hops = 0;
        settle(s, s);
    }

    std::vector<int> pending;
    std::vector<bool> queued(n);
    auto offer = [&](int s, int t) {
        const auto& p = path[s][t];
        if (p.settled || p.hops < 0) return;
        // 同じ始点での比較では再重み付けの +potential[s] を省略できる。
        Key key{p.cost - potential[t], p.hops, t};
        auto& h = candidates[s];
        if (!h.empty() && !(key < h.back())) return;
        h.push_back(key);
        // 同じ頂点の古い候補は新しい候補と同時に不要になる。まとめて削除して各行 O(N) に保つ。
        if (h.size() == 2 * size_t(n)) {
            std::vector<int> last(n);
            for (int i = 0; i < (int)h.size(); ++i) last[h[i].vertex] = i;
            int len = 0;
            for (int i = 0; i < (int)h.size(); ++i)
                if (last[h[i].vertex] == i) h[len++] = h[i];
            h.resize(len);
        }
        if (!queued[s]) {
            queued[s] = true;
            pending.push_back(s);
        }
    };

    for (int rank = 1; rank < n; ++rank) {
        // Initial Report. 各辺について隣の確定列を前回の続きから読む。
        for (int s = 0; s < n; ++s) {
            for (size_t i = 0; i < cursor[s].size(); ++i) {
                int u = g[s][i].first;
                int& j = cursor[s][i];
                while (j < (int)order[u].size() && path[s][order[u][j]].settled) ++j;
                if (j < (int)order[u].size()) offer(s, order[u][j]);
                else if (!candidates[u].empty()) offer(s, candidates[u].back().vertex);
            }
        }
        // Additional Report. 最後の辺 x -> t に対して必要な始点だけに通知する。
        while (!pending.empty()) {
            int u = pending.back();
            pending.pop_back();
            queued[u] = false;
            int t = candidates[u].back().vertex, x = path[u][t].pred;
            for (int s = head[x][u]; s != -1; s = next[x][s]) offer(s, t);
        }
        bool progress = false;
        for (int s = 0; s < n; ++s) {
            if (candidates[s].empty()) continue;
            settle(s, candidates[s].back().vertex);
            progress = true;
        }
        if (!progress) break;
    }

    head.clear();
    next.clear();
    cursor.clear();
    candidates.clear();
    std::vector dist(n, std::vector<T>(n, inf));
    const bool has_cycle = std::ranges::any_of(bad, std::identity{});
    for (int s = 0; s < n; ++s) {
        for (int t : order[s]) dist[s][t] = T(path[s][t].cost);
        if (!has_cycle) continue;
        // 0: 未到達, 1: 到達済み, 2: 負閉路を経由して到達可能。各頂点を高々 2 回処理する。
        std::vector<int> state(n), stack{s};
        state[s] = bad[s] ? 2 : 1;
        while (!stack.empty()) {
            int u = stack.back();
            stack.pop_back();
            if (state[u] == 2) dist[s][u] = -inf;
            for (auto [v, w] : g[u]) {
                int level = bad[v] ? 2 : state[u];
                if (state[v] >= level) continue;
                state[v] = level;
                stack.push_back(v);
            }
        }
    }
    return dist;
}
