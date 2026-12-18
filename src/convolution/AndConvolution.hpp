#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "ZetaMobiusTransform.hpp"

/**
 * @brief AND Convolution (長さは 2 冪)
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
template <class T> std::vector<T> and_convolution(std::vector<T> a, std::vector<T> b) {
    assert(a.size() == b.size());
    superset_zeta_transform(a);
    superset_zeta_transform(b);
    for (int i = 0; i < int(a.size()); ++i) a[i] *= b[i];
    superset_mobius_transform(a);
    return a;
}
