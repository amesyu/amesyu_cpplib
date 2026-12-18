#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief XOR Convolution (Walsh-Hadamard 変換)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/convolution/XorConvolution.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class T> void hadamard_transform(std::vector<T>& a) {
    int n = a.size();
    assert(!n || std::has_single_bit(unsigned(n)));
    for (int w = 1; w < n; w *= 2) {
        for (int i = 0; i < n; i += 2 * w)
            for (int j = i; j < i + w; ++j) {
                T x = a[j], y = a[j + w];
                a[j] = x + y;
                a[j + w] = x - y;
            }
    }
}

template <class T> std::vector<T> xor_convolution(std::vector<T> a, std::vector<T> b) {
    assert(a.size() == b.size());
    hadamard_transform(a);
    hadamard_transform(b);
    for (int i = 0; i < int(a.size()); ++i) a[i] *= b[i];
    hadamard_transform(a);
    for (auto& x : a) x /= int(a.size());
    return a;
}
