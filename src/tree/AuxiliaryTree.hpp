#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "LowestCommonAncestor.hpp"

/**
 * @brief 補助木 (指定頂点と LCA からなる仮想木, 構築 O(k log k))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/tree/AuxiliaryTree.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
struct AuxiliaryTree {
    struct Result {
        // vertices[i] は元の頂点番号. parent[i] は補助木での親の添字 (根は -1).
        std::vector<int> vertices, parent, distance;
    };

    explicit AuxiliaryTree(const Tree& g, int root = 0) : lca(g, root) {}

    Result build(std::vector<int> vertices) const {
        auto cmp = [&](int u, int v) { return lca.in.at(u) < lca.in.at(v); };
        std::sort(vertices.begin(), vertices.end(), cmp);
        int k = vertices.size();
        for (int i = 1; i < k; ++i) vertices.push_back(lca.get(vertices[i - 1], vertices[i]));
        std::sort(vertices.begin(), vertices.end(), cmp);
        vertices.erase(std::unique(vertices.begin(), vertices.end()), vertices.end());
        std::vector<int> stack, parent(vertices.size(), -1), distance(vertices.size());
        for (int i = 0; i < int(vertices.size()); ++i) {
            int v = vertices[i];
            while (!stack.empty() && lca.get(vertices[stack.back()], v) != vertices[stack.back()])
                stack.pop_back();
            if (!stack.empty()) {
                parent[i] = stack.back();
                distance[i] = lca.depth[v] - lca.depth[vertices[parent[i]]];
            }
            stack.push_back(i);
        }
        return {std::move(vertices), std::move(parent), std::move(distance)};
    }

  private:
    LowestCommonAncestor lca;
};
