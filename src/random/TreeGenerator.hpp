#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "RandomGenerator.hpp"

/**
 * @brief 木の生成 (辺リスト, 頂点ラベルはランダム)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/random/TreeGenerator.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
struct TreeGenerator {
    using Edges = std::vector<std::pair<int, int>>;

    explicit TreeGenerator(std::uint64_t seed = 88172645463325252ULL) : rng(seed) {}

    Edges path(int n) { return caterpillar(n, n); }

    Edges star(int n) { return caterpillar(n, 1); }

    Edges caterpillar(int n, int spine) {
        assert(1 <= spine && spine <= n);
        auto p = rng.permutation(n);
        Edges edges;
        for (int i = 1; i < n; ++i)
            edges.emplace_back(p[i < spine ? i - 1 : rng.uniform(0, spine)], p[i]);
        return edges;
    }

    Edges complete(int n, int arity = 2) {
        assert(n >= 1 && arity >= 1);
        auto p = rng.permutation(n);
        Edges edges;
        for (int i = 1; i < n; ++i) edges.emplace_back(p[(i - 1) / arity], p[i]);
        return edges;
    }

    // 一様ランダムなラベル付き木 (Prüfer 列).
    Edges random(int n) {
        assert(n >= 1);
        if (n == 1) return {};
        std::vector<int> code(n - 2), degree(n, 1);
        for (int& v : code) {
            v = rng.uniform(0, n);
            ++degree[v];
        }
        std::priority_queue<int, std::vector<int>, std::greater<int>> leaves;
        for (int i = 0; i < n; ++i)
            if (degree[i] == 1) leaves.push(i);
        Edges edges;
        for (int v : code) {
            edges.emplace_back(leaves.top(), v);
            leaves.pop();
            if (--degree[v] == 1) leaves.push(v);
        }
        int u = leaves.top();
        leaves.pop();
        edges.emplace_back(u, leaves.top());
        return edges;
    }

  private:
    RandomGenerator rng;
};
