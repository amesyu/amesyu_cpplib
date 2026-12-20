#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief BinarySearch
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/binary-search/BinarySearch.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
template <std::integral T, class Pred> T binary_search(T ok, T ng, const Pred& pred) {
    while (true) {
        T mid = std::midpoint(ok, ng);
        if (mid == ok) return ok;
        (pred(mid) ? ok : ng) = mid;
    }
}

template <std::integral T, class Pred> T max_right(T l, T r, Pred pred) {
    assert(l <= r && pred(l));
    while (l < r) {
        T mid = std::midpoint(r, l);
        if (pred(mid))
            l = mid;
        else
            r = mid - 1;
    }
    return l;
}
