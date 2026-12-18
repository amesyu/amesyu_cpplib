#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Xorshift64 (シード指定可, 乱数区間は [l,r))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/random/RandomGenerator.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
struct RandomGenerator {
    using result_type = std::uint64_t;

    explicit RandomGenerator(result_type seed = 88172645463325252ULL) : state(seed) {
        assert(seed != 0);
    }

    static constexpr result_type min() { return 1; }

    static constexpr result_type max() { return UINT64_MAX; }

    result_type operator()() {
        state ^= state << 13;
        state ^= state >> 7;
        state ^= state << 17;
        return state;
    }

    // uniform_int_distribution は char, bool 等を受け付けないため 64 bit で生成して変換する.
    template <std::integral T> T uniform(T l, T r) {
        assert(l < r);
        using W = std::conditional_t<std::is_signed_v<T>, long long, unsigned long long>;
        return T(std::uniform_int_distribution<W>(l, W(r) - 1)(*this));
    }

    std::vector<int> permutation(int n) {
        assert(n >= 0);
        std::vector<int> p(n);
        std::iota(p.begin(), p.end(), 0);
        std::shuffle(p.begin(), p.end(), *this);
        return p;
    }

  private:
    result_type state;
};
