#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Gcd (区間の最大公約数)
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
