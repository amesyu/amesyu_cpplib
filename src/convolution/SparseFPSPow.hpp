#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 疎な形式的冪級数の非負整数乗 (非零項数 k, O(nk))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/convolution/SparseFPSPow.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
// mod は n 以上の素数. f g' = exponent f' g から係数を順に決める.
template <class Mint>
std::vector<Mint> sparse_fps_pow(const std::vector<Mint>& f, long long exponent, int n) {
    assert(exponent >= 0 && 0 <= n && n <= Mint::mod());
    std::vector<Mint> g(n);
    if (!n) return g;
    if (!exponent) {
        g[0] = 1;
        return g;
    }
    int d = 0;
    while (d < int(f.size()) && f[d] == Mint(0)) ++d;
    if (d == int(f.size()) || d > (n - 1) / exponent) return g;
    int offset = d * exponent;
    std::vector<std::pair<int, Mint>> terms;
    for (int j = 1; j + d < int(f.size()) && j + offset < n; ++j)
        if (f[j + d] != Mint(0)) terms.emplace_back(j, f[j + d]);
    g[offset] = f[d].pow(exponent);
    std::vector<Mint> inv(n - offset + 1);
    inv[1] = 1;
    Mint scale = f[d].inv();
    for (int i = 1; i + offset < n; ++i) {
        if (i > 1) inv[i] = -Mint(Mint::mod() / i) * inv[Mint::mod() % i];
        Mint sum = 0;
        for (auto [j, c] : terms) {
            if (j > i) break;
            sum += (Mint(exponent) * j - (i - j)) * c * g[offset + i - j];
        }
        g[offset + i] = sum * scale * inv[i];
    }
    return g;
}
