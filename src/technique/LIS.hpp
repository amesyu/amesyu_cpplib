#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief LIS
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/technique/LIS.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
template<class S>
    requires requires(const S& values) { values.size(); values[0]; }
std::vector<int> lis(const S& values, bool strict = true) {
    std::vector<int> tails, previous(values.size(), -1);
    auto less = [&](int left, int right) { return values[left] < values[right]; };
    for (int index = 0; index < int(values.size()); ++index) {
        auto pos = strict ? std::lower_bound(tails.begin(), tails.end(), index, less)
                          : std::upper_bound(tails.begin(), tails.end(), index, less);
        if (pos != tails.begin()) previous[index] = pos[-1];
        if (pos == tails.end()) tails.push_back(index);
        else *pos = index;
    }
    for (int length = int(tails.size()) - 1; length > 0; --length)
        tails[length - 1] = previous[tails[length]];
    return tails;
}

inline std::vector<int> lis(const char* text, bool strict = true) {
    return lis(std::string_view(text), strict);
}
