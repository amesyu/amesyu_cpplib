#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "ResidualGraph.hpp"

/**
 * @brief Dinic (最大流)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/flow/Dinic.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 * @note Based on AtCoder Library (CC0 1.0)
 */
template <class Cap> struct mf_graph : flow_internal::residual_graph<Cap> {
  private:
    using Base = flow_internal::residual_graph<Cap>;
    using Base::_n;
    using Base::g;
    using typename Base::_edge;

  public:
    using Base::Base;

    Cap flow(int s, int t) { return flow(s, t, std::numeric_limits<Cap>::max()); }

    Cap flow(int s, int t, Cap flow_limit) {
        assert(0 <= s && s < _n);
        assert(0 <= t && t < _n);
        assert(s != t && flow_limit >= 0);

        std::vector<int> level(_n), iter(_n);
        auto bfs = [&]() {
            std::fill(level.begin(), level.end(), -1);
            level[s] = 0;
            std::queue<int> que;
            que.push(s);
            while (!que.empty()) {
                int v = que.front();
                que.pop();
                for (auto e : g[v]) {
                    if (e.cap == 0 || level[e.to] >= 0) continue;
                    level[e.to] = level[v] + 1;
                    if (e.to == t) return;
                    que.push(e.to);
                }
            }
        };
        auto dfs = [&](auto self, int v, Cap up) {
            if (v == s) return up;
            Cap res = 0;
            int level_v = level[v];
            for (int& i = iter[v]; i < int(g[v].size()); i++) {
                _edge& e = g[v][i];
                if (level_v <= level[e.to] || g[e.to][e.rev].cap == 0) continue;
                Cap d = self(self, e.to, std::min(up - res, g[e.to][e.rev].cap));
                if (d <= 0) continue;
                g[v][i].cap += d;
                g[e.to][e.rev].cap -= d;
                res += d;
                if (res == up) break;
            }
            return res;
        };

        Cap flow = 0;
        while (flow < flow_limit) {
            bfs();
            if (level[t] == -1) break;
            std::fill(iter.begin(), iter.end(), 0);
            while (flow < flow_limit) {
                Cap f = dfs(dfs, t, flow_limit - flow);
                if (!f) break;
                flow += f;
            }
        }
        return flow;
    }
};
template <class Cap> using Dinic = mf_graph<Cap>;
