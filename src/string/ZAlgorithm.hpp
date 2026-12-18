#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Z Algorithm (各接尾辞と全体の最長共通接頭辞長)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/ZAlgorithm.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class Sequence> std::vector<int> z_algorithm(const Sequence& s) {
    int n = s.size();
    std::vector<int> z(n);
    for (int i = 1, l = 0, r = 0; i < n; ++i) {
        if (i < r) z[i] = std::min(r - i, z[i - l]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
        if (i + z[i] > r) l = i, r = i + z[i];
    }
    if (n) z[0] = n;
    return z;
}

inline std::vector<int> z_algorithm(const char* s) {
    return z_algorithm(std::string_view(s));
}
