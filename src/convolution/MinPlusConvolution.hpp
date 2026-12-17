#pragma once
#include <bits/stdc++.h>
#include <cassert>
#include "../data-structure/MonotoneMinima.hpp"

/**
 * @brief Min-plus Convolution (片方が下に凸, または両方が上に凸)
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
// b の差分が広義単調増加. O((n+m) log(n+m)).
template <class T>
std::vector<T> min_plus_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    if (a.empty() || b.empty()) return {};
    int n = a.size(), m = b.size();
    auto arg = monotone_minima(n + m - 1, n, [&](int i, int j, int k) {
        if (i < j) return false;
        if (i - k >= m) return true;
        return a[j] + b[i - j] < a[k] + b[i - k];
    });
    std::vector<T> c(n + m - 1);
    for (int i = 0; i < n + m - 1; ++i) c[i] = a[arg[i]] + b[i - arg[i]];
    return c;
}

// 両方の差分が広義単調減少なら最小値は端点にある. O(n+m).
template <class T>
std::vector<T> min_plus_convolution_concave(const std::vector<T>& a, const std::vector<T>& b) {
    if (a.empty() || b.empty()) return {};
    int n = a.size(), m = b.size();
    std::vector<T> c(n + m - 1);
    for (int i = 0; i < n + m - 1; ++i) {
        int l = std::max(0, i - m + 1), r = std::min(i, n - 1);
        c[i] = std::min(a[l] + b[i - l], a[r] + b[i - r]);
    }
    return c;
}
