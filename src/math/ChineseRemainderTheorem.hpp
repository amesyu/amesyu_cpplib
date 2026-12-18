#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "Math.hpp"

/**
 * @brief Chinese Remainder Theorem (中国剰余定理)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/ChineseRemainderTheorem.hpp
 * @date 2026-12-17 16:43 (JST)
 * @commit 9af20d1
 * @note drken1215/algorithm (CC0-1.0) を改変
 * https://github.com/drken1215/algorithm/blob/master/tests/OtherAlgorithmExamples/NumberTheory/chinese_reminder_theorem.cpp
 * @note 戻り値を (r, m) とすると解は x ≡ r (mod m). 解なしの場合は (0, -1)
 */
inline std::pair<long long, long long> ChineseRem(const std::vector<long long> &b,
                                                  const std::vector<long long> &m) {
    assert(b.size() == m.size());
    if (b.empty()) return {0, 1};
    long long R = mod(b[0], m[0]), M = m[0];
    for (int i = 1; i < (int)b.size(); ++i) {
        long long r = mod(b[i], m[i]), n = m[i];
        if (M < n) {
            std::swap(M, n);
            std::swap(R, r);
        }
        long long p, q;
        long long d = extGcd(M, n, p, q);
        if ((r - R) % d != 0) return {0, -1};
        // x = R + M*t とおく。|p| <= n/d <= M なので、先に剰余を取れば積は最小公倍数以下。
        long long md = n / d;
        assert(M <= LLONG_MAX / md);
        long long t = mod((r - R) / d % md * p, md);
        R += M * t;
        M *= md;
    }
    return {R, M};
}
