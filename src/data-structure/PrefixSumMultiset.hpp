#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Prefix Sum Multiset (Treap)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/PrefixSumMultiset.hpp
 * @date 2026-12-18 22:59 (JST)
 * @commit ed29fdd
 * @note 挿入・削除・k 番目・lower_bound・prefix sum・prefix sum の二分探索を O(log N)
 */
template <typename T, typename Compare = std::less<T>>
struct PrefixSumMultiset {
  private:
    struct Node;
    using Ptr = std::unique_ptr<Node>;

    struct Node {
        T val, sum;
        int size = 1;
        unsigned int priority;
        Ptr l, r;

        Node(T val, unsigned int priority) : val(val), sum(val), priority(priority) {}
    };

    Ptr root;
    std::mt19937 rng;
    Compare cmp;

    static int size(const Ptr& t) { return t ? t->size : 0; }
    static T sum(const Ptr& t) { return t ? t->sum : T(0); }

    static void update(Node& t) {
        t.size = 1 + size(t.l) + size(t.r);
        t.sum = t.val + sum(t.l) + sum(t.r);
    }

    static Ptr clone(const Ptr& t) {
        if (!t) return {};
        auto copy = std::make_unique<Node>(t->val, t->priority);
        copy->l = clone(t->l);
        copy->r = clone(t->r);
        update(*copy);
        return copy;
    }

    static Ptr merge(Ptr l, Ptr r) {
        if (!l) return r;
        if (!r) return l;
        if (l->priority > r->priority) {
            l->r = merge(std::move(l->r), std::move(r));
            update(*l);
            return l;
        }
        r->l = merge(std::move(l), std::move(r->l));
        update(*r);
        return r;
    }

    // cmp の順で v 以下と v より後ろに分ける。
    std::pair<Ptr, Ptr> split(Ptr t, const T& v) {
        if (!t) return {};
        if (!cmp(v, t->val)) {
            auto [a, b] = split(std::move(t->r), v);
            t->r = std::move(a);
            update(*t);
            return {std::move(t), std::move(b)};
        }
        auto [a, b] = split(std::move(t->l), v);
        t->l = std::move(b);
        update(*t);
        return {std::move(a), std::move(t)};
    }

    bool erase_one(Ptr& t, const T& x) {
        if (!t) return false;
        if (!cmp(t->val, x) && !cmp(x, t->val)) {
            t = merge(std::move(t->l), std::move(t->r));
            return true;
        }
        bool erased = erase_one(cmp(x, t->val) ? t->l : t->r, x);
        if (erased) update(*t);
        return erased;
    }

  public:
    PrefixSumMultiset(Compare c = Compare()) : rng(std::random_device{}()), cmp(c) {}

    PrefixSumMultiset(const PrefixSumMultiset& other)
        : root(clone(other.root)), rng(other.rng), cmp(other.cmp) {}

    PrefixSumMultiset& operator=(const PrefixSumMultiset& other) {
        if (this != &other) *this = PrefixSumMultiset(other);
        return *this;
    }

    PrefixSumMultiset(PrefixSumMultiset&&) = default;
    PrefixSumMultiset& operator=(PrefixSumMultiset&&) = default;

    int size() const { return size(root); }

    void insert(T x) {
        auto node = std::make_unique<Node>(x, rng());
        auto [l, r] = split(std::move(root), x);
        root = merge(merge(std::move(l), std::move(node)), std::move(r));
    }

    bool erase(T x) { return erase_one(root, x); }

    T get(int k) const { // 0-indexed k-th
        assert(k >= 0 && k < size(root));
        const Node* t = root.get();
        while (t) {
            int lsz = size(t->l);
            if (k == lsz) return t->val;
            if (k < lsz) t = t->l.get();
            else {
                k -= lsz + 1;
                t = t->r.get();
            }
        }
        return T();
    }

    int lower_bound(T x) const {
        const Node* t = root.get();
        int count = 0;
        while (t) {
            if (cmp(t->val, x)) {
                count += size(t->l) + 1;
                t = t->r.get();
            } else {
                t = t->l.get();
            }
        }
        return count;
    }

    int upper_bound(T x) const {
        const Node* t = root.get();
        int count = 0;
        while (t) {
            // t->val <= x => !(x < t->val)
            if (!cmp(x, t->val)) {
                count += size(t->l) + 1;
                t = t->r.get();
            } else {
                t = t->l.get();
            }
        }
        return count;
    }

    T prefix_sum(int k) const {
        if (k <= 0) return 0;
        if (k >= size(root)) return sum(root);
        const Node* t = root.get();
        T res = 0;
        while (t) {
            int lsz = size(t->l);
            if (k == lsz) {
                res += sum(t->l);
                break;
            }
            if (k < lsz) {
                t = t->l.get();
            } else {
                res += sum(t->l) + t->val;
                k -= lsz + 1;
                t = t->r.get();
            }
        }
        return res;
    }

    int lower_bound_prefix_sum(T target) const {
        if (target <= 0) return 0;
        if (sum(root) < target) return size(root) + 1;
        const Node* t = root.get();
        int res_k = 0;
        while (t) {
            T left_sum = sum(t->l);
            if (target <= left_sum) {
                t = t->l.get();
            } else if (target <= left_sum + t->val) {
                return res_k + size(t->l) + 1;
            } else {
                target -= left_sum + t->val;
                res_k += size(t->l) + 1;
                t = t->r.get();
            }
        }
        return res_k;
    }
};
