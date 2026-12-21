#pragma once
#include <concepts>

/**
 * @brief Monoid
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/monoid/Monoid.hpp
 * @date 2026-12-22 02:19 (JST)
 * @commit 165d89b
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

// 区間ごとに mapping の失敗を表す非 static メンバを持つ。
template <class M>
concept BeatsMonoid = LazyMonoid<M> && requires {
    { &M::S::fail } -> std::convertible_to<bool M::S::*>;
};
} // namespace monoid
