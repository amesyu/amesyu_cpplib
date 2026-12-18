#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Rollback Mo (削除の代わりにスナップショットへ巻き戻すオフライン区間クエリ)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/RollbackMo.hpp
 * @date 2026-12-19 00:11 (JST)
 * @commit e43ff2f
 */
// 空区間から追加だけで答えを作り, snapshot() で保存した状態へ rollback() で戻す. O(n√q) 回の追加.
struct RollbackMo {
    explicit RollbackMo(int n) : n(n) { assert(n >= 0); }
    int add(int l, int r) {
        assert(0 <= l && l <= r && r <= n);
        q.emplace_back(l, r);
        return int(q.size()) - 1;
    }
    // reset() は空区間の状態に戻す. snapshot は同時に 1 つだけ使う.
    template <class AL, class AR, class Reset, class Snapshot, class Rollback, class Answer>
    void run(AL add_left, AR add_right, Reset reset, Snapshot snapshot, Rollback rollback, Answer answer) const {
        if (q.empty()) return;
        int block = std::max(1, int(n / std::sqrt(q.size())));
        std::vector<std::vector<int>> groups((n + block - 1) / block + 1);
        reset();
        snapshot();
        for (int i = 0; i < int(q.size()); ++i) {
            auto [l, r] = q[i];
            if (r - l > block) {
                groups[l / block].push_back(i);
                continue;
            }
            for (int j = l; j < r; ++j) add_right(j);
            answer(i);
            rollback();
        }
        for (int b = 0; b < int(groups.size()); ++b) {
            auto& g = groups[b];
            if (g.empty()) continue;
            std::sort(g.begin(), g.end(), [&](int i, int j) { return q[i].second < q[j].second; });
            int border = (b + 1) * block, right = border;
            reset();
            for (int i : g) {
                auto [l, r] = q[i];
                while (right < r) add_right(right++);
                snapshot();
                for (int j = border - 1; j >= l; --j) add_left(j);
                answer(i);
                rollback();
            }
        }
    }
    template <class Add, class Reset, class Snapshot, class Rollback, class Answer>
    void run(Add add, Reset reset, Snapshot snapshot, Rollback rollback, Answer answer) const {
        run(add, add, reset, snapshot, rollback, answer);
    }
  private:
    int n;
    std::vector<std::pair<int, int>> q;
};
