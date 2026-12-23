#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../data-structure/CompressHelper.hpp"
#include "FenwickTree.hpp"

/**
 * @brief CompressedFenwickTree
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/fenwick-tree/CompressedFenwickTree.hpp
 * @date 2026-12-23 18:15 (JST)
 * @commit e5eadce
 */
// 更新する座標を add_key で全て登録し, build してから使う. 未登録の座標の値は 0.
template <class T = long long, class Key = long long>
struct CompressedFenwickTree {
    void add_key(Key p) {
        assert(!built);
        keys.xs.push_back(std::move(p));
    }

    void build() {
        assert(!built);
        built = true;
        keys = CompressHelper<Key>(std::move(keys.xs));
        bit = FenwickTree<T>(keys.size());
    }

    int key_count() const {
        assert(built);
        return keys.size();
    }

    void add(const Key& p, T x) { bit.add(registered(p), x); }
    void set(const Key& p, T x) { bit.set(registered(p), x); }

    // r 未満の座標の和
    T get(const Key& r) const { return bit.get(index(r)); }

    // [l, r) の和
    T sum(const Key& l, const Key& r) const {
        assert(!(r < l));
        return bit.sum(index(l), index(r));
    }

    T all_sum() const { return bit.get(key_count()); }

  private:
    bool built = false;
    CompressHelper<Key> keys;
    FenwickTree<T> bit;

    int index(const Key& p) const {
        assert(built);
        return keys.get(p);
    }

    int registered(const Key& p) const {
        int i = index(p);
        assert(i < keys.size() && keys.xs[i] == p);
        return i;
    }
};
