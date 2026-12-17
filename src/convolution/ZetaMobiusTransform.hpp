#pragma once
#include <bits/stdc++.h>
#include <cassert>

/**
 * @brief 部分集合・上位集合のゼータ変換とメビウス変換
 * @date 2026-12-17 16:11 (JST)
 * @commit b06e13f
 */
namespace subset_internal {
template <bool Superset, bool Inverse, class T> void transform(std::vector<T>& a) {
    int n = a.size();
    assert(!n || std::has_single_bit(unsigned(n)));
    for (int b = 1; b < n; b *= 2) {
        for (int i = 0; i < n; ++i)
            if (!(i & b)) {
                T& to = a[Superset ? i : i + b];
                const T& from = a[Superset ? i + b : i];
                if constexpr (Inverse)
                    to -= from;
                else
                    to += from;
            }
    }
}
} // namespace subset_internal

template <class T> void subset_zeta_transform(std::vector<T>& a) {
    subset_internal::transform<false, false>(a);
}

template <class T> void subset_mobius_transform(std::vector<T>& a) {
    subset_internal::transform<false, true>(a);
}

template <class T> void superset_zeta_transform(std::vector<T>& a) {
    subset_internal::transform<true, false>(a);
}

template <class T> void superset_mobius_transform(std::vector<T>& a) {
    subset_internal::transform<true, true>(a);
}
