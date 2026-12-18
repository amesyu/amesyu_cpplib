#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../graph/GraphTemplate.hpp"

/**
 * @brief Euler Tour (部分木を半開区間 [in[v],out[v]) に変換)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/tree/EulerTour.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
struct EulerTour {
    std::vector<int> in, out, parent, depth, order;

    template <class G>
    explicit EulerTour(const G& g, int root = 0)
        : in(g.size(), -1), out(g.size()), parent(g.size(), -1), depth(g.size()) {
        assert(0 <= root && root < int(g.size()));
        std::vector<int> stack{root}, it(g.size());
        while (!stack.empty()) {
            int v = stack.back();
            if (it[v] == 0) {
                in[v] = order.size();
                order.push_back(v);
            }
            if (it[v] == int(g[v].size())) {
                out[v] = order.size();
                stack.pop_back();
                continue;
            }
            int u = g[v][it[v]++];
            if (u == parent[v]) continue;
            assert(in[u] == -1);
            parent[u] = v;
            depth[u] = depth[v] + 1;
            stack.push_back(u);
        }
        assert(order.size() == in.size());
    }

    std::pair<int, int> idx(int v) const {
        assert(0 <= v && v < int(in.size()));
        return {in[v], out[v]};
    }

    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] < out[u]; }
};
