#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Gcd
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/Gcd.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
namespace monoid {
template <std::integral T = long long>
    requires (!std::same_as<T, bool>)
struct Gcd {
    using S = T;

    static S op(S a, S b) { return std::gcd(a, b); }
    static S e() { return T(0); }
};
} // namespace monoid
