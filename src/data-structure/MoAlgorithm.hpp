#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Mo's Algorithm (オフライン区間クエリ)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/MoAlgorithm.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
struct MoAlgorithm {
    explicit MoAlgorithm(int n) : n(n) { assert(n >= 0); }

    int add(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        q.emplace_back(l, r);
        return int(q.size()) - 1;
    }

    template <class AL, class AR, class DL, class DR, class Answer>
    void run(AL add_left, AR add_right, DL del_left, DR del_right, Answer answer) const {
        if (q.empty()) return;
        int block = std::max(1, int(n / std::sqrt(q.size())));
        std::vector<int> order(q.size());
        std::iota(order.begin(), order.end(), 0);
        std::sort(order.begin(), order.end(), [&](int i, int j) {
            int a = q[i].first / block, b = q[j].first / block;
            if (a != b) return a < b;
            return a % 2 ? q[i].second > q[j].second : q[i].second < q[j].second;
        });
        int l = 0, r = 0;
        for (int i : order) {
            auto [a, b] = q[i];
            while (l > a) add_left(--l);
            while (r < b) add_right(r++);
            while (l < a) del_left(l++);
            while (r > b) del_right(--r);
            answer(i);
        }
    }

    template <class Add, class Del, class Answer> void run(Add add, Del del, Answer answer) const {
        run(add, add, del, del, answer);
    }

  private:
    int n;
    std::vector<std::pair<int, int>> q;
};
