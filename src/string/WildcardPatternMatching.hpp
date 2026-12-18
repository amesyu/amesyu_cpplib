#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../convolution/Convolution.hpp"

/**
 * @brief ワイルドカード付き文字列照合 (両側の ? に対応, O(n log n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/WildcardPatternMatching.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
// 各開始位置で Σ x y (x-y)^2 が 0 かを判定. ワイルドカードは 0 とする.
inline std::vector<bool> wildcard_pattern_matching(std::string_view text, std::string_view pattern,
                                                   char wildcard = '?') {
    int n = text.size(), m = pattern.size();
    if (n < m) return {};
    if (!m) return std::vector<bool>(n + 1, true);
    std::vector<long long> score(n - m + 1);
    auto encode = [&](std::string_view s, int power) {
        std::vector<int> a;
        for (char c : s) {
            int x = c == wildcard ? 0 : static_cast<unsigned char>(c) + 1;
            a.push_back(power == 1 ? x : power == 2 ? x * x : x * x * x);
        }
        return a;
    };
    for (int k = 1; k <= 3; ++k) {
        auto a = encode(text, k), b = encode(pattern, 4 - k);
        std::reverse(b.begin(), b.end());
        auto c = convolution_internal::nonnegative_convolution(a, b);
        for (int i = 0; i <= n - m; ++i) score[i] += (k == 2 ? -2 : 1) * c[i + m - 1];
    }
    std::vector<bool> ans(n - m + 1);
    for (int i = 0; i <= n - m; ++i) ans[i] = score[i] == 0;
    return ans;
}
