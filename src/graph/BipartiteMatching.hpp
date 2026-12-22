#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief BipartiteMatching
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/graph/BipartiteMatching.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
class BipartiteMatching {
    int left_size, right_size;
    std::vector<std::vector<int>> edges;

public:
    BipartiteMatching(int left, int right) : left_size(left), right_size(right), edges(left) {
        assert(left >= 0 && right >= 0);
    }
    void add_edge(int left, int right) {
        assert(0 <= left && left < left_size && 0 <= right && right < right_size);
        edges[left].push_back(right);
    }
    std::vector<std::pair<int, int>> solve() const {
        const int free = left_size;
        std::vector<int> partner(left_size, -1), owner(right_size, free);
        std::vector<int> level(left_size + 1), cursor(left_size), path;
        while (true) {
            std::queue<int> queue;
            std::fill(level.begin(), level.end(), INT_MAX);
            for (int left = 0; left < left_size; ++left) {
                if (partner[left] != -1) continue;
                level[left] = 0;
                queue.push(left);
            }
            while (!queue.empty()) {
                int left = queue.front();
                queue.pop();
                if (level[left] >= level[free]) break;
                for (int right : edges[left]) {
                    int next = owner[right];
                    if (level[next] != INT_MAX) continue;
                    level[next] = level[left] + 1;
                    if (next != free) queue.push(next);
                }
            }
            if (level[free] == INT_MAX) break;
            std::fill(cursor.begin(), cursor.end(), 0);
            for (int start = 0; start < left_size; ++start) {
                if (partner[start] != -1) continue;
                path.push_back(start);
                while (!path.empty()) {
                    int left = path.back();
                    if (cursor[left] == int(edges[left].size())) {
                        level[left] = INT_MAX;
                        path.pop_back();
                        continue;
                    }
                    int right = edges[left][cursor[left]++];
                    int next = owner[right];
                    if (level[next] != level[left] + 1) continue;
                    if (next != free) {
                        path.push_back(next);
                        continue;
                    }
                    while (!path.empty()) {
                        int vertex = path.back();
                        path.pop_back();
                        level[vertex] = INT_MAX;
                        owner[right] = vertex;
                        right = std::exchange(partner[vertex], right);
                    }
                }
            }
        }
        std::vector<std::pair<int, int>> result;
        for (int left = 0; left < left_size; ++left)
            if (partner[left] != -1) result.emplace_back(left, partner[left]);
        return result;
    }
};
