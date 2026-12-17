#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief ソート済み列に対する lower_bound / upper_bound の添字
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
template <class Range, class T, class Compare = std::less<>>
int lower_bound_index(const Range& a, const T& x, Compare comp = {}) {
    return std::lower_bound(a.begin(), a.end(), x, comp) - a.begin();
}

template <class Range, class T, class Compare = std::less<>>
int upper_bound_index(const Range& a, const T& x, Compare comp = {}) {
    return std::upper_bound(a.begin(), a.end(), x, comp) - a.begin();
}
