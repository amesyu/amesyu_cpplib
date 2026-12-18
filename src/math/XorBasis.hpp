#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief XOR 基底 (非負整数)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/XorBasis.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class T = unsigned long long> struct XorBasis {
    int rank() const { return dim; }

    T min_xor(T x) const {
        assert(x >= 0);
        for (int i = bits - 1; i >= 0; --i) x = std::min(x, T(x ^ basis[i]));
        return x;
    }

    T max_xor(T x = 0) const {
        assert(x >= 0);
        for (int i = bits - 1; i >= 0; --i) x = std::max(x, T(x ^ basis[i]));
        return x;
    }

    bool contains(T x) const { return min_xor(x) == 0; }

    bool insert(T x) {
        x = min_xor(x);
        if (!x) return false;
        basis[std::bit_width(std::make_unsigned_t<T>(x)) - 1] = x;
        ++dim;
        return true;
    }

    void merge(const XorBasis& other) {
        for (T x : other.basis)
            if (x) insert(x);
    }

  private:
    static constexpr int bits = std::numeric_limits<T>::digits;
    std::array<T, bits> basis{};
    int dim = 0;
};
