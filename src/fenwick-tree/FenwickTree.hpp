#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief FenwickTree
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/fenwick-tree/FenwickTree.hpp
 * @date 2026-12-21 01:57 (JST)
 * @commit 2171c7a
 * @note FenwickTree : 一点加算・区間和, ExFenwickTree : 区間加算・区間和
 */
template<class T>
struct FenwickTree {
public:
    FenwickTree() : FenwickTree(0) {}
    FenwickTree(int n) : _n(n), v(n, T(0)) {}
    template<class U>
    FenwickTree(const std::vector<U>& a) : _n(int(a.size())), v(a.begin(), a.end()) {
        for (int index = 0; index < _n; ++index) {
            int parent = index | (index + 1);
            if (parent < _n) v[parent] += v[index];
        }
    }

    // a[i] += x
    void add(int i, T x) {
        assert(0 <= i && i < _n);
        i++;
        while (i <= _n) {
            v[i - 1] += x;
            i += i & -i;
        }
    }

    // a[0] + ... + a[i - 1]
    T get(int i) const {
        assert(0 <= i && i <= _n);
        T r = 0;
        while (i >= 1) {
            r += v[i - 1];
            i -= i & -i;
        }
        return r;
    }

    // a[l] + ... + a[r - 1]
    T sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= _n);
        return get(r) - get(l);
    }

    // a[i] = x
    void set(int i, T x) {
        add(i, x - sum(i, i + 1));
    }

    int size() const { return _n; }

private:
    int _n;
    std::vector<T> v;
};

template<class T>
struct ExFenwickTree {
public:
    ExFenwickTree() : ExFenwickTree(0) {}
    ExFenwickTree(int n) : _n(n), p(n + 1), q(n + 1) {}

    // a[l, r) += w
    void add(int l, int r, T w) {
        assert(0 <= l && l <= r && r <= _n);
        p.add(l, -w * l);
        p.add(r, w * r);
        q.add(l, w);
        q.add(r, -w);
    }

    // a[0] + ... + a[r - 1]
    T get(int r) const {
        assert(0 <= r && r <= _n);
        return p.get(r) + q.get(r) * r;
    }

    // a[l] + ... + a[r - 1]
    T sum(int l, int r) const {
        assert(0 <= l && l <= r && r <= _n);
        return get(r) - get(l);
    }

private:
    int _n;
    FenwickTree<T> p, q;
};
