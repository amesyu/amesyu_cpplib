#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../fenwick-tree/FenwickTree.hpp"
#include "Point.hpp"

/**
 * @brief CountPointsInTriangles
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/geometry/CountPointsInTriangles.hpp
 * @date 2026-12-23 17:22 (JST)
 * @commit abe1915
 */
namespace geometry {
template <class T = Integer>
class CountPointsInTriangles {
    // a[i] < p < a[j] (辞書順) のうち、辺 ij より下 / 辺上を含めて下にある点数。
    struct Edge {
        int below = 0, below_or_on = 0;
    };
    std::vector<Point<T>> a;
    std::vector<int> at;
    std::vector<std::vector<Edge>> edges;

public:
    CountPointsInTriangles(const std::vector<Point<T>>& vertices, std::vector<Point<T>> points)
        : a(vertices), at(a.size()), edges(a.size(), std::vector<Edge>(a.size())) {
        int n = a.size();
        assert(n <= 10000);
        std::vector<int> order(n);
        std::iota(order.begin(), order.end(), 0);
        std::sort(order.begin(), order.end(), [&](int i, int j) { return a[i] < a[j]; });
        std::sort(points.begin(), points.end());
        for (int i : order) {
            auto [first, right] = std::equal_range(points.begin(), points.end(), a[i]);
            at[i] = right - first;
            // 辞書順で右側の点だけなら、外積の符号だけで偏角を比較できる。
            std::vector<Point<T>> angles(right, points.end());
            auto less = [&](Point<T> p, Point<T> q) { return cross(a[i], p, q) > 0; };
            std::sort(angles.begin(), angles.end(), less);
            FenwickTree<int> bit(angles.size());
            for (int j : order) {
                if (!(a[i] < a[j])) continue;
                // 右端を進めながら、開区間内の点の偏角の分布を更新する。
                while (right != points.end() && *right < a[j]) {
                    auto it = std::lower_bound(angles.begin(), angles.end(), *right, less);
                    bit.add(it - angles.begin(), 1);
                    ++right;
                }
                auto [l, r] = std::equal_range(angles.begin(), angles.end(), a[j], less);
                edges[i][j] = {bit.get(l - angles.begin()), bit.get(r - angles.begin())};
            }
        }
    }

    int query(int i, int j, int k, bool include_boundary = false) const {
        assert(0 <= std::min({i, j, k}) && std::max({i, j, k}) < int(a.size()));
        if (a[j] < a[i]) std::swap(i, j);
        if (a[k] < a[j]) std::swap(j, k);
        if (a[j] < a[i]) std::swap(i, j);

        Edge ij = edges[i][j], jk = edges[j][k], ik = edges[i][k];
        auto d = cross(a[i], a[j], a[k]);
        if (d == 0) {
            if (!include_boundary) return 0;
            if (a[i] == a[k]) return at[i];
            return ik.below_or_on - ik.below + at[i] + at[k];
        }

        // 上側の折れ線の下から、下側の折れ線の下を引く。
        // ij, jk は両端を除いているので、j と一致する点を別に補う。
        if (d > 0) {
            if (include_boundary) return ik.below_or_on - ij.below - jk.below + at[i] + at[k];
            return ik.below - ij.below_or_on - jk.below_or_on - at[j];
        }
        if (include_boundary)
            return ij.below_or_on + jk.below_or_on + at[i] + at[j] + at[k] - ik.below;
        return ij.below + jk.below - ik.below_or_on;
    }
};
} // namespace geometry
