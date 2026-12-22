#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Eratosthenes
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/Eratosthenes.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 * @note 構築 O(N log log N), 素因数分解 O(log x)
 */
struct Eratosthenes {
public:
    Eratosthenes() : Eratosthenes(1) {}
    Eratosthenes(int n) : n_(n + 1), lpf(n_, 0) {
        for (int i = 2; i < n_; ++i) {
            if (lpf[i]) continue;
            lpf[i] = i;
            primes_.push_back(i);
            for (long long j = 1LL * i * i; j < n_; j += i) {
                if (!lpf[j]) lpf[j] = i;
            }
        }
    }
    bool isPrime(int x) const {
        assert(0 <= x && x < n_);
        return x >= 2 && lpf[x] == x;
    }
    // 素因数を昇順に (重複込みで) 返す
    std::vector<int> get(int x) const {
        assert(1 <= x && x < n_);
        std::vector<int> ret;
        while (x > 1) {
            ret.emplace_back(lpf[x]);
            x /= lpf[x];
        }
        return ret;
    }
    // 最小素因数
    int min_factor(int x) const {
        assert(2 <= x && x < n_);
        return lpf[x];
    }
    const std::vector<int>& primes() const { return primes_; }
private:
    int n_;
    std::vector<int> lpf, primes_;
};

inline std::vector<int> enumerate_primes(int limit) {
    assert(limit >= 0);
    if (limit < 2) return {};
    std::vector<bool> composite(limit / 2 + 1);
    for (int prime = 3; 1LL * prime * prime <= limit; prime += 2) {
        if (composite[prime / 2]) continue;
        for (long long multiple = 1LL * prime * prime; multiple <= limit; multiple += 2 * prime)
            composite[multiple / 2] = true;
    }
    std::vector<int> primes{2};
    for (long long value = 3; value <= limit; value += 2)
        if (!composite[value / 2]) primes.push_back(int(value));
    return primes;
}
