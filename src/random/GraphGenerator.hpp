#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "TreeGenerator.hpp"

/**
 * @brief 単純グラフ生成 (無向, 木, DAG, 二部, 平面)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/random/GraphGenerator.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
struct GraphGenerator {
    using Edges = TreeGenerator::Edges;

    explicit GraphGenerator(std::uint64_t seed = 88172645463325252ULL) : rng(seed) {}

    Edges random(int n, int m) {
        assert(n >= 0);
        Edges edges;
        // (u,v), u<v を v*(v-1)/2+u で番号付けする.
        for (long long x : sample(1LL * n * (n - 1) / 2, m)) {
            int l = 1, r = n;
            while (l + 1 < r) {
                int mid = std::midpoint(l, r);
                if (1LL * mid * (mid - 1) / 2 <= x)
                    l = mid;
                else
                    r = mid;
            }
            edges.emplace_back(x - 1LL * l * (l - 1) / 2, l);
        }
        return edges;
    }

    Edges tree(int n) { return TreeGenerator(rng()).random(n); }

    Edges dag(int n, int m) {
        auto edges = random(n, m);
        auto p = rng.permutation(n);
        for (auto& [u, v] : edges) {
            u = p[u];
            v = p[v];
        }
        return edges;
    }

    Edges bipartite(int l, int r, int m) {
        assert(l >= 0 && r >= 0);
        Edges edges;
        for (long long x : sample(1LL * l * r, m)) edges.emplace_back(x / r, l + x % r);
        return edges;
    }

    // 三角形の面を分割し, 得られた平面グラフから m 辺を選ぶ (非一様).
    Edges planar(int n, int m) {
        assert(n >= 0 && m >= 0 && m <= (n < 3 ? n * (n - 1) / 2 : 3 * n - 6));
        if (n < 3) return random(n, m);
        auto p = rng.permutation(n);
        std::vector<std::array<int, 3>> faces{{p[0], p[1], p[2]}};
        Edges edges{{p[0], p[1]}, {p[1], p[2]}, {p[2], p[0]}};
        for (int i = 3; i < n; ++i) {
            int j = rng.uniform(0, int(faces.size()));
            auto f = faces[j];
            faces[j] = faces.back();
            faces.pop_back();
            for (int k = 0; k < 3; ++k) {
                edges.emplace_back(f[k], p[i]);
                faces.push_back({f[k], f[(k + 1) % 3], p[i]});
            }
        }
        std::shuffle(edges.begin(), edges.end(), rng);
        edges.resize(m);
        return edges;
    }

  private:
    RandomGenerator rng;

    // Floyd の非復元抽出. 密なグラフでも期待 O(m).
    std::vector<long long> sample(long long n, int m) {
        assert(0 <= m && m <= n);
        std::unordered_set<long long> used;
        std::vector<long long> ids;
        for (long long i = n - m; i < n; ++i) {
            auto x = rng.uniform(0LL, i + 1);
            if (used.count(x)) x = i;
            used.insert(x);
            ids.push_back(x);
        }
        std::shuffle(ids.begin(), ids.end(), rng);
        return ids;
    }
};
