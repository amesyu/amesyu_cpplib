#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../math/ModInt.hpp"

/**
 * @brief 998244353 専用の高速畳み込み (radix-4 NTT)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/convolution/Convolution998244353.hpp
 * @date 2026-12-19 00:49 (JST)
 * @commit 56c82dc
 */
namespace convolution998244353_internal {
using u32 = std::uint32_t;
using u64 = std::uint64_t;
constexpr u32 p = 998244353;
constexpr u32 twice = 2 * p;

// 4p < R = 2^32 なので、[0, 2p) の値同士を演算しても同じ範囲に戻せる。
inline u32 add(u32 a, u32 b) { return std::min(a + b, a + b - twice); }
inline u32 sub(u32 a, u32 b) { return std::min(a - b, a - b + twice); }

// Montgomery 積 a b / R (mod p)。回転因子だけを R 倍して持つ。
inline u32 mul(u32 a, u32 b) {
    constexpr u32 neg_inv = 998244351;
    static_assert(neg_inv * p == UINT32_MAX);
    u64 t = u64(a) * b;
    return (t + u64(u32(t) * neg_inv) * p) >> 32;
}

constexpr u32 root(u32 exponent) {
    u64 a = 3, r = (u64(1) << 32) % p;
    for (; exponent; exponent >>= 1, a = a * a % p)
        if (exponent & 1) r = r * a % p;
    return r;
}

template <bool inverse>
inline constexpr auto rates = [] {
    // ビット反転順の隣り合う回転因子の比。k は繰り上がりで消える 1 の個数。
    std::array<u32, 21> table{};
    u32 prev = 0;
    for (int k = 0; k < 21; ++k) {
        u32 step = (p - 1) >> (k + 3);
        u32 delta = (p - 1 + step - prev) % (p - 1);
        table[k] = root(inverse ? p - 1 - delta : delta);
        prev += step;
    }
    return table;
}();

inline void radix2(u32* a, int n) {
    for (int j = 0; j < n / 2; ++j) {
        u32 x = a[j], y = a[j + n / 2];
        a[j] = add(x, y);
        a[j + n / 2] = sub(x, y);
    }
}

// 順変換はビット反転順に出力し、逆変換は同じ順で受け取る。
template <bool inverse> void ntt(std::vector<u32>& a) {
    constexpr u32 imag = root((inverse ? 3 : 1) * ((p - 1) / 4));
    int n = a.size();
    int h = std::countr_zero(unsigned(n));
    if (!inverse && (h & 1)) radix2(a.data(), n);
    for (int stage = 0; stage < h / 2; ++stage) {
        int groups = inverse ? (n >> (2 * stage + 2)) : (1 << (2 * stage + (h & 1)));
        int len = n / (4 * groups);
        u32 w = root(0);
        for (int s = 0; s < groups; ++s) {
            if (s) w = mul(w, rates<inverse>[std::countr_zero(unsigned(s))]);
            u32 w2 = mul(w, w), w3 = mul(w2, w);
            u32* b = a.data() + 4 * s * len;
            for (int j = 0; j < len; ++j) {
                u32 x = b[j], y = b[j + len], z = b[j + 2 * len], t = b[j + 3 * len];
                if constexpr (!inverse) {
                    y = mul(y, w);
                    z = mul(z, w2);
                    t = mul(t, w3);
                    u32 u = add(x, z), v = sub(x, z);
                    u32 r = add(y, t), q = mul(sub(y, t), imag);
                    b[j] = add(u, r);
                    b[j + len] = sub(u, r);
                    b[j + 2 * len] = add(v, q);
                    b[j + 3 * len] = sub(v, q);
                } else {
                    u32 u = add(x, y), v = add(z, t);
                    u32 r = sub(x, y), q = mul(sub(z, t), imag);
                    b[j] = add(u, v);
                    b[j + len] = mul(add(r, q), w);
                    b[j + 2 * len] = mul(sub(u, v), w2);
                    b[j + 3 * len] = mul(sub(r, q), w3);
                }
            }
        }
    }
    if (inverse && (h & 1)) radix2(a.data(), n);
}

inline u32 value(ModInt<998244353> x) { return x.x; }
template <std::integral T> u32 value(T x) {
    auto r = x % int(p);
    if constexpr (std::is_signed_v<T>) {
        if (r < 0) r += int(p);
    }
    return r;
}

template <class T> void store(T& dst, u32 x) {
    x = std::min(x, x - p);
    if constexpr (std::integral<T>) dst = x;
    else dst.x = x;
}

// 短い側を最大 18 項ずつ処理し、剰余演算をまとめる。
template <class T>
std::vector<T> naive(const std::vector<T>& a, const std::vector<T>& b) {
    int n = a.size(), m = b.size(), size = n + m - 1;
    std::vector<T> c(size);
    if (n == 1) {
        u64 x = value(a[0]);
        for (int j = 0; j < m; ++j) store(c[j], x * value(b[j]) % p);
        return c;
    }
    constexpr int block = 18;
    static_assert((UINT64_MAX - (p - 1)) / (p - 1) / (p - 1) >= block);
    std::vector<u64> sum(size);
    for (int l = 0; l < n; l += block) {
        int len = std::min(block, n - l);
        u32 x[block];
        for (int i = 0; i < len; ++i) x[i] = value(a[l + i]);
        for (int j = 0; j < m; ++j) {
            u64 y = value(b[j]);
            for (int i = 0; i < len; ++i) sum[l + j + i] += x[i] * y;
        }
        if (l + len < n)
            for (auto& v : sum) v %= p;
    }
    for (int i = 0; i < size; ++i) store(c[i], sum[i] % p);
    return c;
}
} // namespace convolution998244353_internal

template <class T = int>
    requires (std::same_as<T, ModInt<998244353>> ||
              (std::integral<T> && std::numeric_limits<T>::digits >= 30))
std::vector<T> convolution998244353(const std::vector<T>& a, const std::vector<T>& b) {
    using namespace convolution998244353_internal;
    if (a.empty() || b.empty()) return {};
    assert(a.size() + b.size() - 1 <= (1u << 23));
    int size = a.size() + b.size() - 1;
    if (std::min(a.size(), b.size()) <= 32)
        return a.size() <= b.size() ? naive(a, b) : naive(b, a);

    int n = std::bit_ceil(unsigned(size));
    std::vector<u32> x(n);
    for (int i = 0; i < int(a.size()); ++i) x[i] = value(a[i]);
    ntt<false>(x);
    // 2 回の Montgomery 積に必要な R^2 と逆変換の 1/n をまとめる。
    u32 scale = (u64(1) << (64 - std::countr_zero(unsigned(n)))) % 998244353;
    if (&a == &b) {
        for (auto& v : x) v = mul(mul(v, v), scale);
    } else {
        std::vector<u32> y(n);
        for (int i = 0; i < int(b.size()); ++i) y[i] = value(b[i]);
        ntt<false>(y);
        for (int i = 0; i < n; ++i) x[i] = mul(mul(x[i], y[i]), scale);
    }
    ntt<true>(x);
    std::vector<T> c(size);
    for (int i = 0; i < size; ++i) store(c[i], x[i]);
    return c;
}
