#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../monoid/Monoid.hpp"

/**
 * @brief ダブリング (k 回の遷移先と遷移に付随するモノイド積)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/technique/Doubling.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <monoid::Monoid M> struct Doubling {
    using S = typename M::S;
    using U = unsigned long long;

    // max_steps 回分までの積が S に収まるように上限を指定する.
    Doubling(const std::vector<int>& next, const std::vector<S>& value, U max_steps)
        : limit(max_steps) {
        assert(next.size() == value.size());
        for (int v : next) assert(0 <= v && v < int(next.size()));
        table.emplace_back();
        for (int i = 0; i < int(next.size()); ++i) table[0].emplace_back(next[i], value[i]);
        for (U k = limit >> 1; k; k >>= 1) {
            auto& prev = table.back();
            std::vector<std::pair<int, S>> row;
            for (auto [v, x] : prev) row.emplace_back(prev[v].first, M::op(x, prev[v].second));
            table.push_back(std::move(row));
        }
    }

    std::pair<int, S> jump(int v, U k) const {
        assert(0 <= v && v < int(table[0].size()) && k <= limit);
        S ans = M::e();
        for (int i = 0; k; ++i, k >>= 1)
            if (k & 1) {
                auto [u, x] = table[i][v];
                ans = M::op(ans, x);
                v = u;
            }
        return {v, ans};
    }

    S prod(int v, U k) const { return jump(v, k).second; }

  private:
    U limit;
    std::vector<std::vector<std::pair<int, S>>> table;
};
