#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "EulerTour.hpp"

/**
 * @brief Static Top Tree (木 DP の一点変更・全体再計算 O(log n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/tree/StaticTopTree.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
// DP::Path, DP::Point と以下の演算を用意する.
// vertex(v), add_vertex(v, Point) は頂点に対応する Path を作る.
// add_edge(Path) は親から見た枝 Point に変換する.
// rake(Point, Point) は兄弟を併合し, compress(Path, Path) は上から下に連結する.
// rake は可換かつ結合的, compress は結合的とする.
template <class DP> struct StaticTopTree {
    using Path = typename DP::Path;
    using Point = typename DP::Point;

    template <class G>
    StaticTopTree(const G& g, DP dp, int root = 0) : dp(std::move(dp)), leaf(g.size()) {
        EulerTour tour(g, root);
        std::vector<int> heavy(g.size(), -1);
        auto size = [&](int v) { return tour.out[v] - tour.in[v]; };
        for (int v : tour.order) {
            for (int u : g[v])
                if (u != tour.parent[v] && (heavy[v] < 0 || size(u) > size(heavy[v]))) heavy[v] = u;
        }
        // 軽い辺だけを再帰し, 重いパスはまとめて平衡化する.
        auto build = [&](auto&& self, int head) -> int {
            std::vector<int> path;
            for (int v = head; v != -1; v = heavy[v]) {
                std::vector<int> branches;
                for (int u : g[v])
                    if (u != tour.parent[v] && u != heavy[v]) {
                        int child = self(self, u);
                        branches.push_back(make(Edge, child));
                    }
                int point = branches.empty() ? -1 : join(branches, Rake);
                leaf[v] = make(Vertex, point, -1, v);
                path.push_back(leaf[v]);
            }
            return join(path, Compress);
        };
        top = build(build, root);
    }

    // DP が参照する頂点 v の値を変更した後に呼ぶ.
    void update(int v) {
        for (int i = leaf.at(v); i >= 0; i = nodes[i].parent) pull(i);
    }

    const Path& all_prod() const { return *nodes[top].path; }

    DP dp;

  private:
    enum Kind { Vertex, Edge, Rake, Compress };

    struct Node {
        Kind kind;
        int left, right, v, weight, parent = -1;
        std::optional<Path> path{};
        std::optional<Point> point{};
    };

    std::vector<Node> nodes;
    std::vector<int> leaf;
    int top;

    void pull(int i) {
        auto& x = nodes[i];
        int l = x.left, r = x.right;
        switch (x.kind) {
        case Vertex:
            if (l < 0)
                x.path = dp.vertex(x.v);
            else
                x.path = dp.add_vertex(x.v, *nodes[l].point);
            break;
        case Edge:
            x.point = dp.add_edge(*nodes[l].path);
            break;
        case Rake:
            x.point = dp.rake(*nodes[l].point, *nodes[r].point);
            break;
        case Compress:
            x.path = dp.compress(*nodes[l].path, *nodes[r].path);
            break;
        }
    }

    int make(Kind kind, int l, int r = -1, int v = -1) {
        int i = nodes.size(), weight = kind == Vertex;
        for (int child : {l, r})
            if (child != -1) {
                nodes[child].parent = i;
                weight += nodes[child].weight;
            }
        nodes.push_back({kind, l, r, v, weight});
        pull(i);
        return i;
    }

    // 頂点数の累積和が半分に最も近い境界で区切る.
    int join(const std::vector<int>& a, Kind kind) {
        if (a.size() == 1) return a.front();
        std::vector<int> prefix{0};
        for (int i : a) prefix.push_back(prefix.back() + nodes[i].weight);
        auto merge = [&](auto&& self, int l, int r) -> int {
            if (l + 1 == r) return a[l];
            int half = std::midpoint(prefix[l], prefix[r]);
            int m =
                std::lower_bound(prefix.begin() + l + 1, prefix.begin() + r, half) - prefix.begin();
            if (m == r || (m > l + 1 && prefix[m] - half > half - prefix[m - 1])) --m;
            int left = self(self, l, m), right = self(self, m, r);
            return make(kind, left, right);
        };
        return merge(merge, 0, a.size());
    }
};
