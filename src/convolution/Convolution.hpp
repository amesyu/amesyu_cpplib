#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../math/ModInt.hpp"
#include "../math/PrimitiveRoot.hpp"

/**
 * @brief NTT 畳み込み (mod は素数, 変換長が mod-1 を割り切ること)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/convolution/Convolution.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
namespace convolution_internal {
template <class Mint> void ntt(std::vector<Mint>& a, bool inverse) {
    int n = a.size();
    assert(std::has_single_bit(unsigned(n)) && (Mint::mod() - 1) % n == 0);
    for (int i = 1, j = 0; i < n; ++i) {
        int b = n / 2;
        while (j & b) {
            j ^= b;
            b >>= 1;
        }
        j ^= b;
        if (i < j) std::swap(a[i], a[j]);
    }
    static const Mint root = primitive_root(Mint::mod());
    for (int w = 1; w < n; w *= 2) {
        Mint z = root.pow((Mint::mod() - 1) / (2 * w));
        if (inverse) z = z.inv();
        for (int i = 0; i < n; i += 2 * w) {
            Mint p = 1;
            for (int j = i; j < i + w; ++j) {
                Mint x = a[j], y = a[j + w] * p;
                a[j] = x + y;
                a[j + w] = x - y;
                p *= z;
            }
        }
    }
    if (inverse) {
        Mint inv_n = Mint(n).inv();
        for (auto& x : a) x *= inv_n;
    }
}
} // namespace convolution_internal

template <class Mint> std::vector<Mint> convolution(std::vector<Mint> a, std::vector<Mint> b) {
    if (a.empty() || b.empty()) return {};
    int size = a.size() + b.size() - 1;
    if (std::min(a.size(), b.size()) <= 32) {
        std::vector<Mint> c(size);
        for (int i = 0; i < int(a.size()); ++i)
            for (int j = 0; j < int(b.size()); ++j) c[i + j] += a[i] * b[j];
        return c;
    }
    int n = std::bit_ceil(unsigned(size));
    a.resize(n);
    b.resize(n);
    convolution_internal::ntt(a, false);
    convolution_internal::ntt(b, false);
    for (int i = 0; i < n; ++i) a[i] *= b[i];
    convolution_internal::ntt(a, true);
    a.resize(size);
    return a;
}

namespace convolution_internal {
// 非負整数係数用. 各出力係数は p*q 未満, 変換長は 2^25 以下.
template <class T>
std::vector<long long> nonnegative_convolution(const std::vector<T>& a, const std::vector<T>& b) {
    constexpr int p = 167772161, q = 469762049;
    using P = ModInt<p>;
    using Q = ModInt<q>;
    auto x = convolution(std::vector<P>(a.begin(), a.end()), std::vector<P>(b.begin(), b.end()));
    auto y = convolution(std::vector<Q>(a.begin(), a.end()), std::vector<Q>(b.begin(), b.end()));
    std::vector<long long> c(x.size());
    const Q inv = Q(p).inv();
    for (int i = 0; i < int(c.size()); ++i) c[i] = x[i].x + ((y[i] - x[i].x) * inv).x * p;
    return c;
}
} // namespace convolution_internal
