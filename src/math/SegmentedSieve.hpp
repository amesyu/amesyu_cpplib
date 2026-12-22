#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Eratosthenes.hpp"

/**
 * @brief SegmentedSieve
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/SegmentedSieve.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
class SegmentedSieve {
    long long first, last;
    std::vector<bool> prime_flags;
    std::vector<long long> primes_;

public:
    SegmentedSieve(long long left, long long right) : first(left), last(right) {
        assert(0 <= left && left <= right && right <= 1LL * INT_MAX * INT_MAX + 1);
        if (left == right) return;
        prime_flags.assign(right - left, true);
        for (long long value = left; value < right && value < 2; ++value)
            prime_flags[value - left] = false;
        long long root = std::sqrt((long double)(right - 1));
        while ((root + 1) * (root + 1) < right) ++root;
        while (root * root >= right) --root;
        for (long long prime : enumerate_primes(int(root))) {
            long long start = std::max(prime * prime, (left + prime - 1) / prime * prime);
            for (long long value = start; value < right; value += prime)
                prime_flags[value - left] = false;
        }
        for (long long value = left; value < right; ++value)
            if (prime_flags[value - left]) primes_.push_back(value);
    }
    bool isPrime(long long value) const {
        assert(first <= value && value < last);
        return prime_flags[value - first];
    }
    const std::vector<long long>& primes() const { return primes_; }
};
