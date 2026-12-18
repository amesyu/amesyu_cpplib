#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Xor (区間 XOR)
 */
namespace monoid {
template <std::integral T = long long>
struct Xor {
    using S = T;

    static S op(S a, S b) { return a ^ b; }
    static S e() { return T(0); }
};
} // namespace monoid
