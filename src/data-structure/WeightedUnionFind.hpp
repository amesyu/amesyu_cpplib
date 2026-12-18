#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 重み付き Union Find (ポテンシャル付き, 償却 O(α(n)))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/WeightedUnionFind.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
namespace weighted_uf_internal {
template <class T> T add(T a, T b) {
    return a + b;
}

template <class T> T zero() {
    return T(0);
}

template <class T> T neg(T x) {
    return -x;
}
} // namespace weighted_uf_internal

// diff(x,y) = potential(y) - potential(x).
// 一般の群では inv(potential(x)) * potential(y) とする.
template <class T = long long, T (*op)(T, T) = weighted_uf_internal::add<T>,
          T (*e)() = weighted_uf_internal::zero<T>, T (*inv)(T) = weighted_uf_internal::neg<T>>
struct WeightedUnionFind {
    explicit WeightedUnionFind(int n = 0) : parent_or_size(n, -1), delta(n, e()) {}

    int leader(int v) {
        assert(0 <= v && v < int(parent_or_size.size()));
        int p = parent_or_size[v];
        if (p < 0) return v;
        int root = leader(p);
        delta[v] = op(delta[p], delta[v]);
        return parent_or_size[v] = root;
    }

    int find(int v) { return leader(v); }

    int size(int v) { return -parent_or_size[leader(v)]; }

    bool same(int x, int y) { return leader(x) == leader(y); }

    // 代表元から v までの重み
    T weight(int v) {
        leader(v);
        return delta[v];
    }

    T diff(int x, int y) {
        assert(same(x, y));
        T a = weight(x), b = weight(y);
        return op(inv(a), b);
    }

    // diff(x,y) = w を課す. 成功時は代表元, 矛盾時は -1.
    int merge(int x, int y, T w) {
        int a = leader(x), b = leader(y);
        if (a == b) return op(inv(delta[x]), delta[y]) == w ? a : -1;
        // a -> x -> y -> b の順で合成する.
        T d = op(op(delta[x], w), inv(delta[y]));
        if (parent_or_size[a] > parent_or_size[b]) {
            std::swap(a, b);
            d = inv(d);
        }
        parent_or_size[a] += parent_or_size[b];
        parent_or_size[b] = a;
        delta[b] = d;
        return a;
    }

    // UnionFind と同様, 新しく連結した場合のみ true.
    bool unite(int x, int y, T w) {
        if (same(x, y)) return false;
        merge(x, y, w);
        return true;
    }

    std::vector<std::vector<int>> groups() {
        int n = parent_or_size.size();
        std::vector<std::vector<int>> result(n);
        for (int i = 0; i < n; ++i) result[leader(i)].push_back(i);
        std::erase_if(result, [](const auto& g) { return g.empty(); });
        return result;
    }

  private:
    std::vector<int> parent_or_size;
    std::vector<T> delta; // 親から子への重み. 根は単位元.
};
