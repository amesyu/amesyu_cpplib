#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Xor (区間 XOR)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/Xor.hpp
 * @date 2026-12-18 22:52 (JST)
 * @commit 36d8419
 */
namespace monoid {
template <std::integral T = long long>
struct Xor {
    using S = T;

    static S op(S a, S b) { return a ^ b; }
    static S e() { return T(0); }
};
} // namespace monoid
