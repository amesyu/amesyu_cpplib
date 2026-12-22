#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Math.hpp"

/**
 * @brief BinomArbitraryMod
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/BinomArbitraryMod.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
class BinomArbitraryMod {
    static long long inverse(long long value, int modulus) {
        long long coeff, other;
        extGcd(value, modulus, coeff, other);
        return mod(coeff, modulus);
    }

    struct PrimePower {
        int prime, power;
        long long crt_weight;
        std::vector<int> factorial, inv_factorial, powers;

        PrimePower(int base, int modulus, long long limit, int total) : prime(base), power(modulus) {
            int rest = total / power;
            crt_weight = rest * inverse(rest, power);
            for (int value = 1; value < power; value *= prime) powers.push_back(value);
            int last = int(std::min(limit, power - 1LL));
            factorial.resize(last + 1);
            inv_factorial.resize(last + 1);
            factorial[0] = 1;
            for (int index = 1; index <= last; ++index) {
                int unit = index % prime ? index : 1;
                factorial[index] = 1LL * factorial[index - 1] * unit % power;
            }
            inv_factorial[last] = inverse(factorial[last], power);
            for (int index = last; index > 0; --index) {
                int unit = index % prime ? index : 1;
                inv_factorial[index - 1] = 1LL * inv_factorial[index] * unit % power;
            }
        }

        long long unit_ratio(int row, int column, int rest) const {
            return 1LL * factorial[row] * inv_factorial[column] % power * inv_factorial[rest] % power;
        }
        long long get(long long row, long long column) const {
            long long rest = row - column, result = 1;
            int exponent = 0;
            bool negative = false;
            while (row > 0) {
                int top = row % power, bottom = column % power;
                result = result * unit_ratio(top, bottom, rest % power) % power;
                negative ^= bottom > top;
                row /= prime;
                column /= prime;
                rest /= prime;
                exponent += int(row - column - rest);
                if (exponent >= int(powers.size())) return 0;
            }
            result = result * powers[exponent] % power;
            if (negative && !(prime == 2 && power >= 8)) result = power - result;
            return result;
        }
    };

    long long limit;
    int modulus;
    std::vector<PrimePower> factors;

public:
    explicit BinomArbitraryMod(int modulus) : BinomArbitraryMod(LLONG_MAX, modulus) {}
    BinomArbitraryMod(long long max_n, int modulus) : limit(max_n), modulus(modulus) {
        assert(max_n >= 0 && modulus >= 1);
        int remaining = modulus;
        for (int prime = 2; prime <= remaining / prime; ++prime) {
            if (remaining % prime != 0) continue;
            int power = 1;
            do {
                power *= prime;
                remaining /= prime;
            } while (remaining % prime == 0);
            factors.emplace_back(prime, power, limit, modulus);
        }
        if (remaining > 1) factors.emplace_back(remaining, remaining, limit, modulus);
    }

    long long get(long long row, long long column) const {
        if (column < 0 || row < column || modulus == 1) return 0;
        assert(row <= limit);
        if (factors.size() == 1 && row < factors.front().prime)
            return factors.front().unit_ratio(row, column, row - column);
        long long result = 0;
        for (const auto& factor : factors)
            result = (result + factor.crt_weight * factor.get(row, column)) % modulus;
        return result;
    }
};
