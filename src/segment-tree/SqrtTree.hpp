#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../monoid/Monoid.hpp"

/**
 * @brief Sqrt Tree (静的区間積, 構築 O(n log log n), クエリ O(1))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/SqrtTree.hpp
 * @date 2026-12-18 22:43 (JST)
 * @commit 3fdcf2c
 */
template <monoid::Monoid M>
struct SqrtTree {
    using S = typename M::S;

    explicit SqrtTree(const std::vector<S>& v) : a(v) {
        int n = a.size();
        // 幅 w のブロックを w 個ずつまとめ, ブロック間の積を全て持つ.
        for (int bits = 1; (1LL << bits) < n; bits *= 2) {
            int w = 1 << bits;
            auto& t = layers.emplace_back();
            t.prefix.resize(n, M::e());
            t.suffix.resize(n, M::e());
            for (int i = 0; i < n; ++i) {
                t.prefix[i] = i % w ? M::op(t.prefix[i - 1], a[i]) : a[i];
                int j = n - 1 - i;
                t.suffix[j] = (j + 1 < n && (j + 1) % w) ? M::op(a[j], t.suffix[j + 1]) : a[j];
            }
            int blocks = (n + w - 1) / w;
            t.middle.resize(size_t(blocks) * w, M::e());
            for (int i = 0; i < blocks; ++i) {
                S acc = M::e();
                for (int j = i; j < blocks && j / w == i / w; ++j) {
                    acc = M::op(acc, t.suffix[j * w]);
                    t.middle[size_t(i) * w + j % w] = acc;
                }
            }
        }
    }

    S prod(int l, int r) const {
        assert(0 <= l && l <= r && r <= int(a.size()));
        if (l == r) return M::e();
        --r;
        if (l == r) return a[l];
        if (l + 1 == r) return M::op(a[l], a[r]);
        // 最上位の異なるビットが [bits,2*bits) にある層を選ぶ.
        int msb = std::bit_width(unsigned(l ^ r)) - 1;
        int k = std::bit_width(unsigned(msb)) - 1;
        int w = 1 << (1 << k);
        const auto& t = layers[k];
        int i = l / w + 1, j = r / w - 1;
        S mid = i > j ? M::e() : t.middle[size_t(i) * w + j % w];
        return M::op(M::op(t.suffix[l], mid), t.prefix[r]);
    }

    S get(int p) const { return prod(p, p + 1); }

  private:
    struct Layer {
        std::vector<S> prefix, suffix, middle;
    };

    std::vector<S> a;
    std::vector<Layer> layers;
};
