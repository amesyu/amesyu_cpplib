#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Sum (区間和)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/Sum.hpp
 * @date 2026-12-18 22:52 (JST)
 * @commit 36d8419
 */
namespace monoid {
template <class T = long long>
struct Sum {
    using S = T;

    static S op(S a, S b) { return a + b; }
    static S e() { return T(0); }
};
} // namespace monoid
