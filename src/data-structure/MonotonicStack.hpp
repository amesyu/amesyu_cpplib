#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 単調スタック (左右で最も近い, 自分より小さい要素の添字)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/MonotonicStack.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
// 存在しない場合は -1, n を返す.
template <class T, class Compare = std::less<>>
std::vector<std::pair<int, int>> monotonic_stack(const std::vector<T>& a, Compare comp = {}) {
    int n = a.size();
    std::vector<std::pair<int, int>> ans(n, {-1, n});
    std::vector<int> st;
    for (int dir : {1, -1}) {
        st.clear();
        for (int i = dir > 0 ? 0 : n - 1; 0 <= i && i < n; i += dir) {
            while (!st.empty() && !comp(a[st.back()], a[i])) st.pop_back();
            if (!st.empty()) (dir > 0 ? ans[i].first : ans[i].second) = st.back();
            st.push_back(i);
        }
    }
    return ans;
}
