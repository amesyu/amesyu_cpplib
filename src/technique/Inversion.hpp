#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../data-structure/CompressHelper.hpp"
#include "../fenwick-tree/FenwickTree.hpp"

/**
 * @brief Inversion
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/technique/Inversion.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
template<class S>
    requires requires(const S& values) { values.begin(); values.end(); values.size(); values[0]; }
long long inversion(const S& values) {
    CompressHelper ranks(std::vector(values.begin(), values.end()));
    FenwickTree<int> counts(ranks.size());
    long long result = 0;
    for (int index = int(values.size()) - 1; index >= 0; --index) {
        int rank = ranks.get(values[index]);
        result += counts.get(rank);
        counts.add(rank, 1);
    }
    return result;
}

inline long long inversion(const char* text) {
    return inversion(std::string_view(text));
}
