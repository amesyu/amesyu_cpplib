#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief オイラーの φ 関数
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
inline long long euler_phi(long long n) {
    assert(n >= 1);
    long long ans = n;
    for (long long p = 2; p <= n / p; ++p)
        if (n % p == 0) {
            ans -= ans / p;
            while (n % p == 0) n /= p;
        }
    if (n > 1) ans -= ans / n;
    return ans;
}

inline std::vector<int> euler_phi_table(int n) {
    assert(n >= 0);
    std::vector<int> phi(n + 1);
    std::iota(phi.begin(), phi.end(), 0);
    for (int p = 2; p <= n; ++p)
        if (phi[p] == p)
            for (int i = p; i <= n; i += p) phi[i] -= phi[i] / p;
    return phi;
}
