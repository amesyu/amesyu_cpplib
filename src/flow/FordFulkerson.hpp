#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "ResidualGraph.hpp"

/**
 * @brief Ford-Fulkerson (整数容量, O(F (V+E)))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/flow/FordFulkerson.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class Cap> struct FordFulkerson : flow_internal::residual_graph<Cap> {
  private:
    using Base = flow_internal::residual_graph<Cap>;
    using Base::_n;
    using Base::g;

  public:
    using Base::Base;

    Cap flow(int s, int t, Cap limit = std::numeric_limits<Cap>::max()) {
        assert(0 <= s && s < _n && 0 <= t && t < _n && s != t && limit >= 0);
        std::vector<bool> used(_n);
        auto dfs = [&](auto&& self, int v, Cap f) -> Cap {
            if (v == t) return f;
            used[v] = true;
            for (auto& e : g[v]) {
                if (!e.cap || used[e.to]) continue;
                Cap d = self(self, e.to, std::min(f, e.cap));
                if (d) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
            return 0;
        };
        Cap ans = 0;
        while (ans < limit) {
            std::fill(used.begin(), used.end(), false);
            Cap d = dfs(dfs, s, limit - ans);
            if (!d) break;
            ans += d;
        }
        return ans;
    }
};
