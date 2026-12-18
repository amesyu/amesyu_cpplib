#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Trie.hpp"

/**
 * @brief Aho-Corasick (複数パターンの出現回数)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/AhoCorasick.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
struct AhoCorasick : private Trie {
    int add(std::string_view s) {
        assert(fail.empty());
        terminal.push_back(insert(s));
        return int(terminal.size()) - 1;
    }

    void build() {
        fail.assign(nodes.size(), 0);
        order = {0};
        for (int i = 0; i < int(order.size()); ++i) {
            int v = order[i];
            for (auto [c, u] : nodes[v].child) {
                if (v) fail[u] = move(fail[v], c);
                order.push_back(u);
            }
        }
    }

    int move(int v, char c) const {
        assert(0 <= v && v < int(fail.size()));
        while (true) {
            int u = next(v, c);
            if (u >= 0) return u;
            if (v == 0) return 0;
            v = fail[v];
        }
    }

    // add の順に返す. 空文字列は |text|+1 回.
    std::vector<int> count(std::string_view text) const {
        assert(!fail.empty());
        std::vector<int> freq(nodes.size());
        int v = 0;
        ++freq[v];
        for (char c : text) {
            v = move(v, c);
            ++freq[v];
        }
        for (int i = int(order.size()) - 1; i > 0; --i) freq[fail[order[i]]] += freq[order[i]];
        std::vector<int> ans;
        for (int u : terminal) ans.push_back(freq[u]);
        return ans;
    }

  private:
    std::vector<int> terminal, fail, order;
};
