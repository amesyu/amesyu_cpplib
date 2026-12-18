#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Gcd (区間の最大公約数)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/Gcd.hpp
 * @date 2026-12-18 22:52 (JST)
 * @commit 36d8419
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
