#pragma once
#include <cassert>
#include <bits/stdc++.h>

namespace rolling_hash_internal {
inline constexpr long long modulus = (1LL << 61) - 1;

inline long long multiply(long long left, long long right) {
    __uint128_t product = __uint128_t(left) * right;
    long long folded = (product >> 61) + (product & modulus);
    return folded >= modulus ? folded - modulus : folded;
}

inline long long concat(long long left, long long right, long long shift) {
    long long result = multiply(left, shift) + right;
    return result >= modulus ? result - modulus : result;
}

inline long long encode(char symbol) {
    return static_cast<unsigned char>(symbol) + 1;
}

inline long long slice(long long left, long long right, long long shift) {
    long long result = right - multiply(left, shift);
    return result < 0 ? result + modulus : result;
}
}

/**
 * @brief RollingHash
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/RollingHash.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 * @note get(l, r) は s[l, r) のハッシュ値
 */
struct RollingHash {
public:
    static constexpr long long MOD = rolling_hash_internal::modulus;
    static long long base() {
        static const long long value = [] {
            std::random_device random;
            return std::uniform_int_distribution<long long>(257, MOD - 2)(random);
        }();
        return value;
    }
    RollingHash() : RollingHash("") {}
    RollingHash(const std::string& s) : n_(s.size()), prefix(n_ + 1), power(n_ + 1) {
        const long long radix = base();
        power[0] = 1;
        for (int index = 0; index < n_; ++index) {
            long long code = rolling_hash_internal::encode(s[index]);
            prefix[index + 1] = rolling_hash_internal::concat(prefix[index], code, radix);
            power[index + 1] = rolling_hash_internal::multiply(power[index], radix);
        }
    }
    long long get(int l, int r) const {
        assert(0 <= l && l <= r && r <= n_);
        return rolling_hash_internal::slice(prefix[l], prefix[r], power[r - l]);
    }
    int size() const { return n_; }
private:
    int n_;
    std::vector<long long> prefix, power;
};
