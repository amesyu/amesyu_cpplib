#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../graph/GraphTemplate.hpp"

/**
 * @brief EulerTour
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/tree/EulerTour.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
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
