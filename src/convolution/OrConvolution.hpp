#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "ZetaMobiusTransform.hpp"

/**
 * @brief OR Convolution (長さは 2 冪)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/convolution/OrConvolution.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class T> std::vector<T> or_convolution(std::vector<T> a, std::vector<T> b) {
    assert(a.size() == b.size());
    subset_zeta_transform(a);
    subset_zeta_transform(b);
    for (int i = 0; i < int(a.size()); ++i) a[i] *= b[i];
    subset_mobius_transform(a);
    return a;
}
