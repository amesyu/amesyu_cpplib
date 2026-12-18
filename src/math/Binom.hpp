#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Binomial Coefficient (二項係数, 素数 mod)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/Binom.hpp
 * @date 2026-12-18 23:45 (JST)
 * @commit 278a296
 * @note Binom(n, mod) で [0, n] の階乗を前計算 O(n). mod は素数かつ 0 <= n < mod <= 2^31 - 1
 */
struct Binom {
public:
    Binom(int n = 2000000, long long mod = 998244353) : n_(n), mod_(mod) {
        assert(0 <= n && n < mod && 2 <= mod && mod <= (1LL << 31) - 1);
        fac.resize(n + 1);
        finv.resize(n + 1);
        fac[0] = 1;
        for (int i = 1; i <= n; ++i) fac[i] = fac[i - 1] * i % mod_;
        finv[n] = pow_mod(fac[n], mod_ - 2);
        for (int i = n; i >= 1; --i) finv[i - 1] = finv[i] * i % mod_;
    }
    long long factorial(int n) const {
        if (n < 0) return 0;
        assert(n <= n_);
        return fac[n];
    }
    long long inv_factorial(int n) const {
        if (n < 0) return 0;
        assert(n <= n_);
        return finv[n];
    }
    // nCk
    long long get(int n, int k) const {
        if (n < 0 || k < 0 || n < k) return 0;
        assert(n <= n_);
        return fac[n] * (finv[k] * finv[n - k] % mod_) % mod_;
    }
    // nPk
    long long perm(int n, int k) const {
        if (n < 0 || k < 0 || n < k) return 0;
        assert(n <= n_);
        return fac[n] * finv[n - k] % mod_;
    }
private:
    int n_;
    long long mod_;
    std::vector<long long> fac, finv;
    long long pow_mod(long long a, long long e) const {
        long long r = 1;
        a %= mod_;
        while (e) {
            if (e & 1) r = r * a % mod_;
            a = a * a % mod_;
            e >>= 1;
        }
        return r;
    }
};
