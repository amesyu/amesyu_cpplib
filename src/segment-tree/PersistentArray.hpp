#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief 永続配列 (set は新しい版を返す, get / set は O(log n))
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/PersistentArray.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
template <class T> struct PersistentArray {
    explicit PersistentArray(int n = 0, T x = T{}) : PersistentArray(std::vector<T>(n, x)) {}

    explicit PersistentArray(const std::vector<T>& a) : n(a.size()), root(build(a, 0, n)) {}

    int size() const { return n; }

    T get(int p) const {
        assert(0 <= p && p < n);
        auto v = root.get();
        int l = 0, r = n;
        while (l + 1 < r) {
            int m = (l + r) / 2;
            if (p < m)
                v = v->left.get(), r = m;
            else
                v = v->right.get(), l = m;
        }
        return v->value;
    }

    PersistentArray set(int p, T x) const {
        assert(0 <= p && p < n);
        auto res = *this;
        res.root = update(root, 0, n, p, x);
        return res;
    }

  private:
    struct Node;
    using Ptr = std::shared_ptr<const Node>;

    struct Node {
        T value;
        Ptr left, right;
    };

    int n;
    Ptr root;

    static Ptr build(const std::vector<T>& a, int l, int r) {
        if (l == r) return {};
        if (l + 1 == r) return std::make_shared<Node>(Node{a[l], {}, {}});
        int m = (l + r) / 2;
        return std::make_shared<Node>(Node{T{}, build(a, l, m), build(a, m, r)});
    }

    static Ptr update(const Ptr& v, int l, int r, int p, const T& x) {
        auto u = std::make_shared<Node>(*v);
        if (l + 1 == r)
            u->value = x;
        else {
            int m = (l + r) / 2;
            if (p < m)
                u->left = update(v->left, l, m, p, x);
            else
                u->right = update(v->right, m, r, p, x);
        }
        return u;
    }
};
