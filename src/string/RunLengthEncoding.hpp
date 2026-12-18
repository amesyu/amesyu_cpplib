#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Run Length Encoding
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/RunLengthEncoding.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
inline std::vector<std::pair<char, int>> RunLengthEncoding(const std::string& s) {
    std::vector<std::pair<char, int>> res;
    for(int i = 0; i < (int)s.size(); ++i) {
        if(i == 0 || res.back().first != s[i]) {
            res.emplace_back(s[i], 1);
        } else {
            res.back().second++;
        }
    }
    return res;
}
