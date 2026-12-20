#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Min
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/Min.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
namespace monoid {
template <class T = long long>
struct Min {
    static_assert(std::numeric_limits<T>::is_specialized);
    using S = T;

    static S op(S a, S b) { return std::min(a, b); }
    static S e() {
        if constexpr (std::numeric_limits<T>::has_infinity)
            return std::numeric_limits<T>::infinity();
        return std::numeric_limits<T>::max();
    }
};
} // namespace monoid
