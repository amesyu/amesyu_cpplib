#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Xor
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/Xor.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 */
namespace monoid {
template <std::integral T = long long>
struct Xor {
    using S = T;

    static S op(S a, S b) { return a ^ b; }
    static S e() { return T(0); }
};
} // namespace monoid
