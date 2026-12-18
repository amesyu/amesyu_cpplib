#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Bit Vector (rank は O(1), select は O(log n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/BitVector.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
struct BitVector {
    explicit BitVector(int n = 0) : n(n), bits(n / 64 + 1), sum(bits.size() + 1) {}

    void set(int i, bool b = true) {
        assert(0 <= i && i < n);
        auto mask = 1ULL << (i % 64);
        if (b)
            bits[i / 64] |= mask;
        else
            bits[i / 64] &= ~mask;
        built = false;
    }

    void build() {
        for (int i = 0; i < int(bits.size()); ++i) sum[i + 1] = sum[i] + std::popcount(bits[i]);
        built = true;
    }

    bool get(int i) const {
        assert(0 <= i && i < n);
        return bits[i / 64] >> (i % 64) & 1;
    }

    // [0,r) にある b の個数
    int rank(int r, bool b = true) const {
        assert(built && 0 <= r && r <= n);
        int ones = sum[r / 64] + std::popcount(bits[r / 64] & ((1ULL << (r % 64)) - 1));
        return b ? ones : r - ones;
    }

    // 0-indexed. 存在しなければ n.
    int select(int k, bool b = true) const {
        assert(k >= 0);
        int l = 0, r = n;
        while (l < r) {
            int m = (l + r) / 2;
            if (rank(m + 1, b) > k)
                r = m;
            else
                l = m + 1;
        }
        return l;
    }

  private:
    int n;
    std::vector<unsigned long long> bits;
    std::vector<int> sum;
    bool built = false;
};
