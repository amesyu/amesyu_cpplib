#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Manacher (中心 i/2 の最長回文の長さ, 2n-1 要素)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/Manacher.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class Sequence> std::vector<int> manacher(const Sequence& s) {
    int n = s.size();
    if (!n) return {};
    std::vector<int> len(2 * n - 1);
    for (int even = 0; even <= 1; ++even) {
        int l = 0, r = -1;
        for (int i = even; i < n; ++i) {
            int k = i > r
                        ? 1 - even
                        : std::min(r - i + 1, (len[2 * (l + r - i + even) - even] + 1 - even) / 2);
            while (i - k - even >= 0 && i + k < n && s[i - k - even] == s[i + k]) ++k;
            len[2 * i - even] = 2 * k - 1 + even;
            if (i + k - 1 > r) l = i - k + 1 - even, r = i + k - 1;
        }
    }
    return len;
}

inline std::vector<int> manacher(const char* s) {
    return manacher(std::string_view(s));
}
