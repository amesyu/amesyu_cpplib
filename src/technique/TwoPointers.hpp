#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 尺取り法 (各 l で条件を満たす最長の [l,r) の右端)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/technique/TwoPointers.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
// can_add(r) は要素 r を追加できるかを判定. 区間を縮めても条件を満たすこと.
template <class Add, class Remove, class Check>
std::vector<int> two_pointers(int n, Add add, Remove remove, Check can_add) {
    std::vector<int> right(n);
    for (int l = 0, r = 0; l < n; ++l) {
        while (r < n && can_add(r)) add(r++);
        right[l] = r;
        if (l == r)
            ++r;
        else
            remove(l);
    }
    return right;
}
