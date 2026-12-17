#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief スライド最小値 (比較関数を指定可, O(n))
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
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
