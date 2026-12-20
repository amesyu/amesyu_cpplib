#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief LowerUpperBound
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/binary-search/LowerUpperBound.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
template <class Range, class T, class Compare = std::less<>>
int lower_bound_index(const Range& a, const T& x, Compare comp = {}) {
    return std::lower_bound(a.begin(), a.end(), x, comp) - a.begin();
}

template <class Range, class T, class Compare = std::less<>>
int upper_bound_index(const Range& a, const T& x, Compare comp = {}) {
    return std::upper_bound(a.begin(), a.end(), x, comp) - a.begin();
}
