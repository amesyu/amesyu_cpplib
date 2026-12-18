#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Trie (重複可, 文字列・接頭辞の個数)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/Trie.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
struct Trie {
    int insert(std::string_view s) {
        int v = 0;
        ++nodes[v].pass;
        for (char c : s) {
            int u = next(v, c);
            if (u < 0) {
                u = nodes.size();
                nodes[v].child[c] = u;
                nodes.emplace_back();
            }
            v = u;
            ++nodes[v].pass;
        }
        ++nodes[v].end;
        return v;
    }

    int find(std::string_view s) const {
        int v = 0;
        for (char c : s) {
            v = next(v, c);
            if (v < 0) break;
        }
        return v;
    }

    int count(std::string_view s) const {
        int v = find(s);
        return v < 0 ? 0 : nodes[v].end;
    }

    int prefix_count(std::string_view s) const {
        int v = find(s);
        return v < 0 ? 0 : nodes[v].pass;
    }

    int size() const { return nodes[0].pass; }

  protected:
    struct Node {
        std::map<char, int> child;
        int pass = 0, end = 0;
    };

    std::vector<Node> nodes{Node{}};

    int next(int v, char c) const {
        auto it = nodes[v].child.find(c);
        return it == nodes[v].child.end() ? -1 : it->second;
    }
};
