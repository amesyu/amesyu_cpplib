#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Max (区間最大値)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/Max.hpp
 * @date 2026-12-18 22:52 (JST)
 * @commit 36d8419
 */
namespace monoid {
template <class T = long long>
struct Max {
    static_assert(std::numeric_limits<T>::is_specialized);
    using S = T;

    static S op(S a, S b) { return std::max(a, b); }
    static S e() {
        if constexpr (std::numeric_limits<T>::has_infinity)
            return -std::numeric_limits<T>::infinity();
        return std::numeric_limits<T>::lowest();
    }
};
} // namespace monoid
