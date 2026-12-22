#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief PrefixFunction
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/PrefixFunction.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
template<class S>
    requires requires(const S& values) { values.size(); values[0]; }
std::vector<int> prefix_function(const S& values) {
    std::vector<int> prefix(values.size());
    for (int index = 1; index < int(values.size()); ++index) {
        int length = prefix[index - 1];
        while (length && values[length] != values[index]) length = prefix[length - 1];
        prefix[index] = length + (values[length] == values[index]);
    }
    return prefix;
}

inline std::vector<int> prefix_function(const char* text) {
    return prefix_function(std::string_view(text));
}
