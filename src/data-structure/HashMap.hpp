#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief HashMap
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/data-structure/HashMap.hpp
 * @date 2026-12-22 02:42 (JST)
 * @commit 464b6b8
 */
template <std::integral Key, class T>
    requires (sizeof(Key) <= 8)
class HashMap {
  public:
    using key_type = Key;
    using mapped_type = T;
    using value_type = std::pair<const Key, T>;

  private:
    using Slot = std::optional<value_type>;
    std::vector<Slot> table;
    int n = 0;

    static unsigned hash(Key key) {
        // グローバル変数の初期化中に使っても、最初の挿入から同じシードを使う。
        static const std::uint64_t seed = [] {
            std::random_device rd;
            return (std::uint64_t(rd()) << 32) ^ rd() ^
                   std::uint64_t(std::chrono::steady_clock::now().time_since_epoch().count());
        }();
        // SplitMix64 の finalizer。負数も符号なし 64 bit で演算する。
        std::uint64_t x = std::uint64_t(key) + seed;
        x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
        x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
        return unsigned(x ^ (x >> 31));
    }

    static unsigned capacity(int count) {
        assert(0 <= count && count <= (1 << 30));
        return std::bit_ceil(std::max(8u, 2u * unsigned(count)));
    }

    unsigned locate(Key key) const {
        unsigned mask = unsigned(table.size()) - 1;
        unsigned i = hash(key) & mask;
        while (table[i] && table[i]->first != key) i = (i + 1) & mask;
        return i;
    }

    template <class S> class Iter {
        friend HashMap;
        template <class> friend class Iter;
        S *p, *last;
        Iter(S* p, S* last) : p(p), last(last) {}

        void skip() {
            while (p != last && !*p) ++p;
        }

      public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = HashMap::value_type;
        using difference_type = std::ptrdiff_t;
        using reference = decltype(**std::declval<S*>());
        using pointer = std::remove_reference_t<reference>*;

        Iter() : p(nullptr), last(nullptr) {}
        template <class U> requires std::convertible_to<U*, S*>
        Iter(const Iter<U>& it) : p(it.p), last(it.last) {}
        reference operator*() const { return **p; }
        pointer operator->() const { return &**p; }
        bool operator==(const Iter&) const = default;
        Iter& operator++() {
            ++p;
            skip();
            return *this;
        }
        Iter operator++(int) {
            Iter old = *this;
            ++*this;
            return old;
        }
    };

  public:
    using iterator = Iter<Slot>;
    using const_iterator = Iter<const Slot>;

    explicit HashMap(int count = 0) : table(capacity(count)) {}
    HashMap(const HashMap&) = default;
    HashMap(HashMap&& other) : HashMap() { swap(other); }
    HashMap& operator=(HashMap other) {
        swap(other);
        return *this;
    }
    void swap(HashMap& other) noexcept {
        table.swap(other.table);
        std::swap(n, other.n);
    }

    int size() const { return n; }
    bool empty() const { return n == 0; }

    void clear() {
        for (auto& s : table) s.reset();
        n = 0;
    }

    void reserve(int count) {
        unsigned cap = capacity(count);
        if (cap <= table.size()) return;
        std::vector<Slot> old(cap);
        old.swap(table);
        for (auto& s : old)
            if (s) table[locate(s->first)].emplace(std::move(*s));
    }

    iterator end() { return {table.data() + table.size(), table.data() + table.size()}; }
    const_iterator end() const { return {table.data() + table.size(), table.data() + table.size()}; }
    iterator begin() {
        iterator it(table.data(), end().p);
        it.skip();
        return it;
    }
    const_iterator begin() const {
        const_iterator it(table.data(), end().p);
        it.skip();
        return it;
    }

    iterator find(Key key) {
        auto p = &table[locate(key)];
        return *p ? iterator(p, end().p) : end();
    }
    const_iterator find(Key key) const {
        auto p = &table[locate(key)];
        return *p ? const_iterator(p, end().p) : end();
    }
    bool contains(Key key) const { return table[locate(key)].has_value(); }
    int count(Key key) const { return contains(key); }
    T get(Key key, T fallback = T()) const {
        const auto& s = table[locate(key)];
        return s ? s->second : std::move(fallback);
    }

    template <class... Args>
    std::pair<iterator, bool> try_emplace(Key key, Args&&... args) {
        unsigned i = locate(key);
        if (table[i]) return {iterator(&table[i], end().p), false};
        // 負荷率は最大 1/2。既存キーの更新では拡張しない。
        if (2u * unsigned(n) == table.size()) {
            // 引数が表内の値を参照している場合に備えて、再配置の前に構築する。
            T value(std::forward<Args>(args)...);
            reserve(n + 1);
            i = locate(key);
            table[i].emplace(key, std::move(value));
        } else {
            table[i].emplace(std::piecewise_construct, std::tie(key),
                             std::forward_as_tuple(std::forward<Args>(args)...));
        }
        ++n;
        return {iterator(&table[i], end().p), true};
    }
    std::pair<iterator, bool> insert(value_type x) {
        return try_emplace(x.first, std::move(x.second));
    }
    std::pair<iterator, bool> insert_or_assign(Key key, T value) {
        auto result = try_emplace(key, std::move(value));
        if (!result.second) result.first->second = std::move(value);
        return result;
    }
    T& operator[](Key key) { return try_emplace(key).first->second; }

    bool erase(Key key) {
        unsigned i = locate(key);
        if (!table[i]) return false;
        unsigned mask = unsigned(table.size()) - 1;
        // 探索経路に空き i を含む要素だけを前に詰める。
        for (unsigned j = (i + 1) & mask; table[j]; j = (j + 1) & mask) {
            unsigned home = hash(table[j]->first) & mask;
            if (((i - home) & mask) < ((j - home) & mask)) {
                table[i].emplace(std::move(*table[j]));
                i = j;
            }
        }
        table[i].reset();
        --n;
        return true;
    }
};

template <class T = int> using HashMapInt = HashMap<int, T>;
template <class T = long long> using HashMapll = HashMap<long long, T>;
