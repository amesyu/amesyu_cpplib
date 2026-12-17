#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief 整数の二分探索 (ok から ng に向かって最後に真となる点)
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
template <std::integral T, class Pred> T binary_search(T ok, T ng, const Pred& pred) {
    while (true) {
        T mid = std::midpoint(ok, ng);
        if (mid == ok) return ok;
        (pred(mid) ? ok : ng) = mid;
    }
}

template <std::integral T, class Pred> T max_right(T l, T r, Pred pred) {
    assert(l <= r && pred(l));
    while (l < r) {
        T mid = std::midpoint(r, l);
        if (pred(mid))
            l = mid;
        else
            r = mid - 1;
    }
    return l;
}
