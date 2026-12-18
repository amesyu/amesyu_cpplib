#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../graph/GraphTemplate.hpp"
#include "../convolution/Convolution.hpp"
#include "../fenwick-tree/FenwickTree.hpp"

/**
 * @brief 木の距離頻度表 (最長パス分解と畳み込み, O(n log n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/tree/FrequencyTableOfTreeDistance.hpp
 * @date 2026-12-18 23:15 (JST)
 * @commit f713eb2
 * @note https://codeforces.com/blog/entry/157677
 */
namespace tree_distance_internal {
using Poly = std::vector<int>;

// ans には順序付きで加算し、最後に 2 で割る。距離 0 や n 以上の項は不要。
inline void accumulate_product(std::vector<long long>& ans, const Poly& a, const Poly& b,
                               int shift, int scale) {
    if (std::min(a.size(), b.size()) <= 32) {
        for (int i = 0; i < int(a.size()); ++i) {
            long long x = 1LL * scale * a[i];
            int end = std::min(int(b.size()), int(ans.size()) - shift - i);
            for (int j = std::max(0, 1 - shift - i); j < end; ++j)
                ans[i + j + shift] += x * b[j];
        }
        return;
    }
    auto c = convolution_internal::nonnegative_convolution(a, b);
    int end = std::min(int(c.size()), int(ans.size()) - shift);
    for (int i = std::max(0, 1 - shift); i < end; ++i) ans[i + shift] += scale * c[i];
}

// 同じ指数に寄与する係数をパス上の位置で圧縮する。
struct Bucket {
    std::vector<int> pos;
    FenwickTree<int> bit;

    int rank(int i) const { return std::lower_bound(pos.begin(), pos.end(), i) - pos.begin(); }
    void add(int i, int x) { bit.add(rank(i), x); }
    int before(int i) const { return bit.get(rank(i)); }
    int after(int i) const { return bit.sum(rank(i + 1), bit.size()); }
};

// 本来の距離 t+u+|i-j| に加えて計上された t+u-|i-j| の正の項を除く。
inline void correct(std::vector<long long>& ans, const std::vector<Poly>& groups) {
    int len = groups.size();
    std::vector<int> order;
    std::vector<Bucket> left(len), right(2 * len - 1);
    for (int i = 0; i < len; ++i) {
        if (groups[i].empty()) continue;
        order.push_back(i);
        for (int t = 1; t < int(groups[i].size()); ++t) {
            left[t + i].pos.push_back(i);
            right[t + len - 1 - i].pos.push_back(i);
        }
    }
    for (auto& v : left) v.bit = FenwickTree<int>(v.pos.size());
    for (auto& v : right) v.bit = FenwickTree<int>(v.pos.size());
    std::sort(order.begin(), order.end(), [&](int i, int j) {
        return groups[i].size() < groups[j].size();
    });
    for (int i : order) {
        auto f = groups[i];
        f[0] = 0; // パス上の頂点との対は、枝側で 1 回だけ数える。
        int d = int(f.size()) - 1;
        // 処理済みの枝の高さは d 以下。a = t - |i-j| は -d < a < d だけ必要。
        Poly b(2 * d);
        for (int a = 1 - d; a < d; ++a) {
            int l = a + i, r = a + len - 1 - i;
            // 各グループの定数項 (パス上の頂点) は BIT に入れず直接数える。
            if (a < 0) b[a + d] = (l >= 0) + (r >= 0);
            if (l >= 0) b[a + d] += left[l].before(i);
            b[a + d] += right[r].after(i);
        }
        accumulate_product(ans, f, b, -d, -2);
        for (int t = 1; t <= d; ++t) {
            left[t + i].add(i, f[t]);
            right[t + len - 1 - i].add(i, f[t]);
        }
    }
}
} // namespace tree_distance_internal

// ans[d] は距離 d の異なる頂点の非順序対の個数。
template <class G> std::vector<long long> frequency_table_of_tree_distance(const G& g) {
    using namespace tree_distance_internal;
    int n = g.size();
    std::vector<long long> ans(n);
    if (n <= 1) return ans;

    std::vector<int> parent(n, -1), height(n, 1), heavy(n, -1), order{0};
    for (int i = 0; i < int(order.size()); ++i) {
        int v = order[i];
        for (int u : g[v]) {
            if (u == parent[v]) continue;
            parent[u] = v;
            order.push_back(u);
        }
    }
    assert(int(order.size()) == n);
    std::reverse(order.begin(), order.end());
    for (int v : order) {
        int p = parent[v];
        if (p != -1 && height[p] <= height[v]) {
            height[p] = height[v] + 1;
            heavy[p] = v;
        }
    }

    // 各パスの先頭だけに部分木の深さ分布を持つ。全パスの長さの和は n。
    std::vector<Poly> depth(n);
    for (int head : order) {
        if (parent[head] != -1 && heavy[parent[head]] == head) continue;
        int len = height[head];
        auto& forward = depth[head];
        forward.assign(len, 1);
        if (len == 1) continue;

        std::vector<Poly> groups(len);
        bool branched = false;
        int i = 0;
        for (int v = head; v != -1; v = heavy[v], ++i) {
            auto& f = groups[i];
            for (int u : g[v]) {
                if (u == parent[v] || u == heavy[v]) continue;
                branched = true;
                if (f.empty()) f.push_back(1);
                if (height[u] >= int(f.size())) f.resize(height[u] + 1);
                for (int t = 0; t < height[u]; ++t) f[t + 1] += depth[u][t];
                // 同じ子の部分木内の対は、その子のパスで集計済み。
                accumulate_product(ans, depth[u], depth[u], 2, -1);
            }
        }
        if (!branched) {
            for (int d = 1; d < len; ++d) ans[d] += 2LL * (len - d);
            continue;
        }

        Poly backward(2 * len - 1);
        for (int j = 0; j < len; ++j) {
            auto& f = groups[j];
            ++backward[len - 1 - j];
            if (f.empty()) continue;
            for (int t = 1; t < int(f.size()); ++t) {
                forward[j + t] += f[t];
                backward[len - 1 - j + t] += f[t];
            }
            // 同じ位置に属する対は二重に掛かるので 1 回分を引く。
            accumulate_product(ans, f, f, 0, -1);
        }
        accumulate_product(ans, forward, backward, 1 - len, 2);
        correct(ans, groups);
    }
    for (auto& x : ans) x /= 2;
    return ans;
}
