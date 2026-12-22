#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "BinomArbitraryMod.hpp"

/**
 * @brief BinomPrefixSum
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/BinomPrefixSum.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
class BinomPrefixSum {
    BinomArbitraryMod binom;
    int block, modulus;
    std::vector<int> totals;
    std::vector<std::vector<int>> table;

public:
    explicit BinomPrefixSum(int max_n, int modulus = 998244353, int block_size = 0)
        : binom(max_n, modulus), block(block_size), modulus(modulus), totals(max_n + 1) {
        assert(block >= 0);
        if (!block) block = std::max(1, int(std::sqrt(max_n)));
        totals[0] = 1 % modulus;
        for (int row = 1; row <= max_n; ++row) totals[row] = 2LL * totals[row - 1] % modulus;
        for (int group = 0; group <= max_n / block; ++group) {
            int row = group * block;
            auto& sums = table.emplace_back((group + 1) / 2 + 1);
            long long prefix = sums[0] = totals[0];
            for (int part = 1; part < int(sums.size()); ++part) {
                for (int column = (part - 1) * block + 1; column <= part * block; ++column)
                    prefix += binom.get(row, column);
                sums[part] = prefix % modulus;
            }
        }
    }

    long long sum(int row, int last) const {
        if (row < 0 || last < 0) return 0;
        assert(row < int(totals.size()));
        if (last >= row) return totals[row];
        bool mirror = last >= row - last;
        if (mirror) last = row - 1 - last;
        int group = row / block, part = (last + block / 2) / block;
        int column = part * block;
        long long result = table[group][part];
        for (int step = group * block; column && step < row; ++step) {
            result = 2 * result - binom.get(step, column);
            if (result < 0) result += modulus;
            if (result >= modulus) result -= modulus;
        }
        for (int index = column + 1; index <= last; ++index) result += binom.get(row, index);
        for (int index = column; index > last; --index) result -= binom.get(row, index);
        return mod(mirror ? totals[row] - result : result, modulus);
    }
};
