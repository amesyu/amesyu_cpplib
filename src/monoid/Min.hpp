#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Min (区間最小値)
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
