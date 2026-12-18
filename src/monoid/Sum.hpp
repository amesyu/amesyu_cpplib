#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Sum (区間和)
 */
namespace monoid {
template <class T = long long>
struct Sum {
    using S = T;

    static S op(S a, S b) { return a + b; }
    static S e() { return T(0); }
};
} // namespace monoid
