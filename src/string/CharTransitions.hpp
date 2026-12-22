#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief CharTransitions
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/CharTransitions.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
class CharTransitions {
    using Edge = std::pair<char, int>;
    std::vector<Edge> edges;

public:
    using const_iterator = std::vector<Edge>::const_iterator;
    const_iterator begin() const { return edges.begin(); }
    const_iterator end() const { return edges.end(); }
    std::size_t size() const { return edges.size(); }
    bool empty() const { return edges.empty(); }

    const_iterator lower_bound(char symbol) const {
        return std::ranges::lower_bound(edges, symbol, {}, &Edge::first);
    }
    const_iterator find(char symbol) const {
        auto pos = lower_bound(symbol);
        return pos != end() && pos->first == symbol ? pos : end();
    }
    bool contains(char symbol) const { return find(symbol) != end(); }
    std::size_t count(char symbol) const { return contains(symbol); }
    const int& at(char symbol) const {
        auto pos = find(symbol);
        if (pos == end()) throw std::out_of_range("CharTransitions::at");
        return pos->second;
    }
    std::pair<int, bool> insert(char symbol, int target) {
        auto pos = lower_bound(symbol);
        if (pos != end() && pos->first == symbol) return {pos->second, false};
        edges.emplace(pos, symbol, target);
        return {target, true};
    }
};
