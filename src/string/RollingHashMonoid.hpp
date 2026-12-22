#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "RollingHash.hpp"

/**
 * @brief RollingHashMonoid
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/RollingHashMonoid.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
inline long long rolling_hash_power(long long exponent) {
    assert(exponent >= 0);
    using rolling_hash_internal::multiply;
    constexpr int limit = 1'000'000;
    if (exponent <= limit) {
        static const auto powers = [] {
            std::vector<long long> table(limit + 1);
            const long long radix = RollingHash::base();
            table[0] = 1;
            for (int index = 1; index <= limit; ++index)
                table[index] = multiply(table[index - 1], radix);
            return table;
        }();
        return powers[exponent];
    }
    long long result = 1, factor = RollingHash::base();
    while (exponent) {
        if (exponent & 1) result = multiply(result, factor);
        exponent >>= 1;
        if (exponent) factor = multiply(factor, factor);
    }
    return result;
}

class RollingHashMonoid {
    long long hash_ = 0, length_ = 0;

public:
    using S = RollingHashMonoid;

    RollingHashMonoid() = default;
    explicit RollingHashMonoid(char symbol) : hash_(rolling_hash_internal::encode(symbol)), length_(1) {}
    explicit RollingHashMonoid(std::string_view text) : length_(text.size()) {
        const long long radix = RollingHash::base();
        for (char symbol : text)
            hash_ = rolling_hash_internal::concat(hash_, rolling_hash_internal::encode(symbol), radix);
    }
    RollingHashMonoid(long long hash, long long length) : hash_(hash), length_(length) {
        assert(0 <= hash && hash < RollingHash::MOD && length >= 0);
        assert(length || !hash);
    }

    long long hash() const { return hash_; }
    long long size() const { return length_; }
    bool operator==(const S&) const = default;

    S operator+(const S& other) const {
        if (!length_) return other;
        if (!other.length_) return *this;
        if (length_ > LLONG_MAX - other.length_) throw std::overflow_error("RollingHashMonoid length");
        long long shift = rolling_hash_power(other.length_);
        return {rolling_hash_internal::concat(hash_, other.hash_, shift), length_ + other.length_};
    }
    S& operator+=(const S& other) { return *this = *this + other; }
    static S op(const S& left, const S& right) { return left + right; }
    static S e() { return {}; }

    S pow(long long count) const {
        assert(count >= 0);
        if (!count || !length_) return {};
        if (count == 1) return *this;
        if (count > LLONG_MAX / length_) throw std::overflow_error("RollingHashMonoid length");
        long long length = length_ * count;
        long long result = 0, block = hash_, shift = rolling_hash_power(length_);
        while (count) {
            if (count & 1) result = rolling_hash_internal::concat(result, block, shift);
            count >>= 1;
            if (!count) break;
            block = rolling_hash_internal::concat(block, block, shift);
            shift = rolling_hash_internal::multiply(shift, shift);
        }
        return {result, length};
    }
};

class RollingHashPrefix {
    std::vector<long long> prefix;

public:
    explicit RollingHashPrefix(std::string_view text = {}) : prefix(text.size() + 1) {
        const long long radix = RollingHash::base();
        for (int index = 0; index < size(); ++index) {
            long long code = rolling_hash_internal::encode(text[index]);
            prefix[index + 1] = rolling_hash_internal::concat(prefix[index], code, radix);
        }
    }
    int size() const { return int(prefix.size()) - 1; }
    RollingHashMonoid get(int left, int right) const {
        assert(0 <= left && left <= right && right <= size());
        int length = right - left;
        long long shift = rolling_hash_power(length);
        return {rolling_hash_internal::slice(prefix[left], prefix[right], shift), length};
    }
};
