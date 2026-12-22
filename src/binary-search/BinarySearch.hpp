#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief BinarySearch
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/binary-search/BinarySearch.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
template <std::integral T, class F>
    requires (!std::same_as<std::remove_cv_t<T>, bool>)
T binary_search(T ok, T ng, const F& f) {
    while (true) {
        T mid = std::midpoint(ok, ng);
        if (mid == ok) return ok;
        (f(mid) ? ok : ng) = mid;
    }
}

template <std::integral T, class F>
    requires (!std::same_as<std::remove_cv_t<T>, bool>)
T max_right(T l, T r, F f) {
    assert(l <= r && f(l));
    while (l < r) {
        T mid = std::midpoint(r, l);
        if (f(mid))
            l = mid;
        else
            r = mid - 1;
    }
    return l;
}
