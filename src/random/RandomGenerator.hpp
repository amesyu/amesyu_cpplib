#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief RandomGenerator
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/random/RandomGenerator.hpp
 * @date 2026-12-23 16:40 (JST)
 * @commit 3a0fb6f
 */
struct RandomGenerator {
    using result_type = std::uint64_t;

    RandomGenerator() : RandomGenerator(time_seed()) {}

    explicit RandomGenerator(result_type seed) : state(seed) {
        assert(seed != 0);
        // 小さいシードでも初回から上位ビットがばらつくよう、SplitMix64 の finalizer を使う。
        // 各操作は 0 を 0 に写す全単射なので、非零のシードから状態 0 にはならない。
        state = (state ^ (state >> 30)) * 0xbf58476d1ce4e5b9ULL;
        state = (state ^ (state >> 27)) * 0x94d049bb133111ebULL;
        state ^= state >> 31;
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

    static result_type time_seed() {
        // 時計が同じ値を返す間に続けて生成した場合も、シードを変える。
        static std::atomic<result_type> counter{0};
        const auto now = std::chrono::system_clock::now().time_since_epoch().count();
        const result_type seed = result_type(now) + counter.fetch_add(1, std::memory_order_relaxed);
        return seed == 0 ? 1 : seed;
    }
};
