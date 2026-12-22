#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief RunLengthEncoding
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/string/RunLengthEncoding.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
template<class S>
std::vector<std::pair<typename S::value_type, int>> rle(const S& values) {
    std::vector<std::pair<typename S::value_type, int>> runs;
    for (const auto& value : values) {
        if (runs.empty() || runs.back().first != value) runs.emplace_back(value, 1);
        else ++runs.back().second;
    }
    return runs;
}

inline auto rle(const char* text) {
    return rle(std::string_view(text));
}

inline std::vector<std::pair<char, int>> RunLengthEncoding(const std::string& text) {
    return rle(text);
}

template<class S>
auto RunLengthEncoding(const S& values) {
    return rle(values);
}
