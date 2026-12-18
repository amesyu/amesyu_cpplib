#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../graph/GraphTemplate.hpp"
#include "../convolution/Convolution.hpp"

/**
 * @brief 木の距離頻度表 (重心分解 + 畳み込み, O(n log² n))
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
// ans[d] は距離 d の異なる頂点の非順序対の個数.
template <class G> std::vector<long long> frequency_table_of_tree_distance(const G& g) {
    int n = g.size();
    std::vector<long long> ans(n);
    std::vector<int> parent(n), sz(n), depth(n);
    std::vector<bool> removed(n);
    auto collect = [&](int root, int p) {
        std::vector<int> order{root};
        parent[root] = p;
        depth[root] = 0;
        for (int i = 0; i < int(order.size()); ++i) {
            int v = order[i];
            sz[v] = 1;
            for (int u : g[v])
                if (u != parent[v] && !removed[u]) {
                    parent[u] = v;
                    depth[u] = depth[v] + 1;
                    order.push_back(u);
                }
        }
        return order;
    };
    auto count = [&](const std::vector<int>& freq, int sign) {
        auto c = convolution_internal::nonnegative_convolution(freq, freq);
        for (int d = 1; d < std::min(n, int(c.size())); ++d) ans[d] += sign * c[d];
    };
    auto solve = [&](auto&& self, int root) -> void {
        auto order = collect(root, -1);
        if (order.size() == 1) return;
        int centroid = root;
        for (int i = int(order.size()) - 1; i > 0; --i) {
            int v = order[i];
            if (sz[v] > int(order.size()) / 2) {
                centroid = v;
                break;
            }
            sz[parent[v]] += sz[v];
        }
        removed[centroid] = true;
        std::vector<int> total{1};
        for (int u : g[centroid])
            if (!removed[u]) {
                std::vector<int> freq(1);
                for (int v : collect(u, centroid)) {
                    int d = depth[v] + 1;
                    if (d >= int(freq.size())) freq.resize(d + 1);
                    ++freq[d];
                }
                // 同じ枝に属する対を除き, 重心を通るパスだけを数える.
                count(freq, -1);
                if (total.size() < freq.size()) total.resize(freq.size());
                for (int d = 1; d < int(freq.size()); ++d) total[d] += freq[d];
            }
        count(total, 1);
        for (int u : g[centroid])
            if (!removed[u]) self(self, u);
    };
    if (n) solve(solve, 0);
    for (auto& x : ans) x /= 2;
    return ans;
}
