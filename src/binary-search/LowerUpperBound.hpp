#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief ソート済み列に対する lower_bound / upper_bound の添字
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/binary-search/LowerUpperBound.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class Range, class T, class Compare = std::less<>>
int lower_bound_index(const Range& a, const T& x, Compare comp = {}) {
    return std::lower_bound(a.begin(), a.end(), x, comp) - a.begin();
}

template <class Range, class T, class Compare = std::less<>>
int upper_bound_index(const Range& a, const T& x, Compare comp = {}) {
    return std::upper_bound(a.begin(), a.end(), x, comp) - a.begin();
}
