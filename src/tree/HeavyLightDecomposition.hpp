#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../graph/GraphTemplate.hpp"

/**
 * @brief HeavyLightDecomposition
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/tree/HeavyLightDecomposition.hpp
 * @date 2026-12-22 23:31 (JST)
 * @commit ebec1e7
 * @note 参考: https://nyaannyaan.github.io/library/tree/heavy-light-decomposition.hpp
 * @note G は Graph / std::vector<std::vector<int>> など g[v] で隣接リストが取れる型
 */
template <class G = Graph>
struct HeavyLightDecomposition {
 private:
  void build() {
    std::vector<int> order;
    order.reserve(g.size());
    order.push_back(root);
    for (int index = 0; index < int(order.size()); ++index) {
      int vertex = order[index];
      auto& edges = g[vertex];
      if (edges.size() >= 2 && int(edges[0]) == par[vertex])
        std::swap(edges[0], edges[1]);
      for (int child : edges) {
        if (child == par[vertex]) continue;
        par[child] = vertex;
        depth[child] = depth[vertex] + 1;
        order.push_back(child);
      }
    }
    for (int vertex : std::views::reverse(order)) {
      size[vertex] = 1;
      auto& edges = g[vertex];
      for (auto& child : edges) {
        if (child == par[vertex]) continue;
        size[vertex] += size[child];
        if (size[child] > size[edges[0]]) std::swap(child, edges[0]);
      }
    }

    order.clear();
    order.push_back(root);
    while (!order.empty()) {
      int vertex = order.back();
      order.pop_back();
      down[vertex] = id++;
      up[vertex] = down[vertex] + size[vertex];
      for (int index = int(g[vertex].size()) - 1; index >= 0; --index) {
        int child = g[vertex][index];
        if (child == par[vertex]) continue;
        nxt[child] = index == 0 ? nxt[vertex] : child;
        order.push_back(child);
      }
    }
  }

  // [u, v)
  std::vector<std::pair<int, int>> ascend(int u, int v) const {
    std::vector<std::pair<int, int>> res;
    while (nxt[u] != nxt[v]) {
      res.emplace_back(down[u], down[nxt[u]]);
      u = par[nxt[u]];
    }
    if (u != v) res.emplace_back(down[u], down[v] + 1);
    return res;
  }

  // (u, v]
  std::vector<std::pair<int, int>> descend(int u, int v) const {
    if (u == v) return {};
    if (nxt[u] == nxt[v]) return {{down[u] + 1, down[v]}};
    auto res = descend(u, par[nxt[v]]);
    res.emplace_back(down[nxt[v]], down[v]);
    return res;
  }

 public:
  G& g;
  int root, id;
  std::vector<int> size, depth, down, up, nxt, par;
  HeavyLightDecomposition(G& _g, int _root = 0)
      : g(_g),
        root(_root),
        id(0),
        size(g.size(), 0),
        depth(g.size(), 0),
        down(g.size(), -1),
        up(g.size(), -1),
        nxt(g.size(), root),
        par(g.size(), root) {
    build();
  }

  std::pair<int, int> idx(int i) const { return std::make_pair(down[i], up[i]); }

  template <typename F>
  void path_query(int u, int v, bool vertex, const F& f) const {
    int l = lca(u, v);
    for (auto&& [a, b] : ascend(u, l)) {
      int s = a + 1, t = b;
      s > t ? f(t, s) : f(s, t);
    }
    if (vertex) f(down[l], down[l] + 1);
    for (auto&& [a, b] : descend(l, v)) {
      int s = a, t = b + 1;
      s > t ? f(t, s) : f(s, t);
    }
  }

  template <typename F>
  void path_noncommutative_query(int u, int v, bool vertex, const F& f) const {
    int l = lca(u, v);
    for (auto&& [a, b] : ascend(u, l)) f(a + 1, b);
    if (vertex) f(down[l], down[l] + 1);
    for (auto&& [a, b] : descend(l, v)) f(a, b + 1);
  }

  template <typename F>
  void subtree_query(int u, bool vertex, const F& f) const {
    f(down[u] + int(!vertex), up[u]);
  }

  int lca(int a, int b) const {
    while (nxt[a] != nxt[b]) {
      if (down[a] < down[b]) std::swap(a, b);
      a = par[nxt[a]];
    }
    return depth[a] < depth[b] ? a : b;
  }

  int dist(int a, int b) const { return depth[a] + depth[b] - depth[lca(a, b)] * 2; }
};
