#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Binary Trie (多重集合, 一括 XOR, 順位, XOR 最小値・最大値)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/segment-tree/BinaryTrie.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
// 0 <= x < 2^Bits. 順位・大小のクエリは各値を bias と XOR してから評価する.
template <class T = unsigned int, int Bits = std::numeric_limits<T>::digits> struct BinaryTrie {
    static_assert(Bits > 0 && Bits <= std::numeric_limits<T>::digits);

    int size() const { return nodes[0].size; }

    bool empty() const { return size() == 0; }

    bool contains(T x) const { return count(x) != 0; }

    void insert(T x, int n = 1) {
        assert(valid(x) && n > 0 && n <= INT_MAX - size());
        change(0, Bits - 1, x ^ mask, n);
    }

    void erase(T x, int n = 1) {
        assert(n > 0 && n <= count(x));
        change(0, Bits - 1, x ^ mask, -n);
    }

    void xor_all(T x) {
        assert(valid(x));
        mask ^= x;
    }

    int count(T x) const {
        if (!valid(x)) return 0;
        int v = 0;
        for (int i = Bits - 1; i >= 0 && v != -1; --i) v = nodes[v].child[((x ^ mask) >> i) & 1];
        return freq(v);
    }

    T kth_smallest(int k, T bias = 0) const {
        assert(0 <= k && k < size() && valid(bias));
        int v = 0;
        T ans = 0;
        for (int i = Bits - 1; i >= 0; --i) {
            int b = ((bias ^ mask) >> i) & 1;
            int cnt = freq(nodes[v].child[b]);
            if (k >= cnt) {
                k -= cnt;
                ans |= T(1) << i;
                b ^= 1;
            }
            v = nodes[v].child[b];
        }
        return ans;
    }

    T kth_largest(int k, T bias = 0) const {
        assert(0 <= k && k < size());
        return kth_smallest(size() - 1 - k, bias);
    }

    T min_xor(T x = 0) const { return kth_smallest(0, x); }

    T max_xor(T x = 0) const { return kth_largest(0, x); }

    // x 未満 / x 以下の個数 (0-indexed の挿入位置).
    int lower_bound(T x, T bias = 0) const {
        assert(valid(bias));
        if (x <= 0) return 0;
        if (!valid(x)) return size();
        int ans = 0, v = 0;
        for (int i = Bits - 1; i >= 0 && v != -1; --i) {
            int b = ((mask ^ bias) >> i) & 1;
            if (x >> i & 1) {
                ans += freq(nodes[v].child[b]);
                b ^= 1;
            }
            v = nodes[v].child[b];
        }
        return ans;
    }

    int upper_bound(T x, T bias = 0) const { return lower_bound(x, bias) + count(x ^ bias); }

  private:
    struct Node {
        int size = 0, child[2] = {-1, -1};
    };

    std::vector<Node> nodes{Node{}};
    std::vector<int> unused;
    T mask = 0;

    static bool valid(T x) { return x >= 0 && (x >> (Bits - 1)) <= 1; }

    int freq(int v) const { return v < 0 ? 0 : nodes[v].size; }

    int allocate() {
        if (unused.empty()) {
            nodes.emplace_back();
            return int(nodes.size()) - 1;
        }
        int v = unused.back();
        unused.pop_back();
        nodes[v] = Node{};
        return v;
    }

    void change(int v, int i, T x, int delta) {
        nodes[v].size += delta;
        if (i < 0) return;
        int b = (x >> i) & 1;
        int u = nodes[v].child[b];
        if (u == -1) {
            u = allocate();
            nodes[v].child[b] = u;
        }
        change(u, i - 1, x, delta);
        if (nodes[u].size == 0) {
            nodes[v].child[b] = -1;
            unused.push_back(u);
        }
    }
};
