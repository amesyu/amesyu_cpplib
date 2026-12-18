#pragma once
#include <concepts>

/**
 * @brief モノイドと遅延伝播の作用の型制約
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/Monoid.hpp
 * @date 2026-12-18 22:43 (JST)
 * @commit 3fdcf2c
 */
namespace monoid {
// 結合則と単位元の性質は利用側で保証する。
template <class M>
concept Monoid = std::copyable<typename M::S> &&
    requires(const typename M::S& a, const typename M::S& b) {
        { M::op(a, b) } -> std::same_as<typename M::S>;
        { M::e() } -> std::same_as<typename M::S>;
    };

// composition(f, g) は g の後に f を適用する。
template <class M>
concept LazyMonoid = Monoid<M> && std::copyable<typename M::F> &&
    requires(const typename M::F& f, const typename M::F& g, const typename M::S& x) {
        { M::mapping(f, x) } -> std::same_as<typename M::S>;
        { M::composition(f, g) } -> std::same_as<typename M::F>;
        { M::id() } -> std::same_as<typename M::F>;
    };
} // namespace monoid
