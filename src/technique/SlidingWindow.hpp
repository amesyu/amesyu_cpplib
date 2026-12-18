#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief スライド最小値 (比較関数を指定可, O(n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/technique/SlidingWindow.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class T, class Compare = std::less<>>
std::vector<T> sliding_window(const std::vector<T>& a, int k, Compare better = {}) {
    assert(k > 0);
    std::deque<int> q;
    std::vector<T> ans;
    for (int i = 0; i < int(a.size()); ++i) {
        if (!q.empty() && q.front() <= i - k) q.pop_front();
        while (!q.empty() && !better(a[q.back()], a[i])) q.pop_back();
        q.push_back(i);
        if (i + 1 >= k) ans.push_back(a[q.front()]);
    }
    return ans;
}
