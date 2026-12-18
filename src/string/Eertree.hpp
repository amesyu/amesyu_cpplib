#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Eertree (回文木, 節点 0 と 1 は長さ -1 と 0 の根)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/Eertree.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
struct Eertree {
    struct Node {
        int len, link, occ = 0;
        std::map<char, int> next{};
    };

    Eertree() : nodes{{-1, 0}, {0, 0}} {}

    explicit Eertree(std::string_view s) : Eertree() {
        for (char c : s) add(c);
    }

    // 追加後の最長回文接尾辞の節点を返す.
    int add(char c) {
        text.push_back(c);
        int v = extendable(last, c);
        if (!nodes[v].next.count(c)) {
            int len = nodes[v].len + 2;
            int link = len == 1 ? 1 : nodes[extendable(nodes[v].link, c)].next.at(c);
            nodes[v].next[c] = nodes.size();
            nodes.push_back({len, link});
        }
        last = nodes[v].next.at(c);
        ++nodes[last].occ;
        return last;
    }

    int size() const { return int(nodes.size()) - 2; }

    const Node& operator[](int i) const { return nodes.at(i); }

    std::vector<int> counts() const {
        std::vector<int> freq(nodes.size());
        for (int i = int(nodes.size()) - 1; i >= 2; --i) {
            freq[i] += nodes[i].occ;
            freq[nodes[i].link] += freq[i];
        }
        return freq;
    }

  private:
    int last = 1;
    std::string text;
    std::vector<Node> nodes;

    int extendable(int v, char c) const {
        int i = int(text.size()) - 2;
        while (i < nodes[v].len || text[i - nodes[v].len] != c) v = nodes[v].link;
        return v;
    }
};
