#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/data-structure/HashMap.hpp"

// main より前の挿入と main 内の検索でハッシュが一致することを確認する。
HashMapInt<> global = [] {
    HashMapInt<> m;
    for (int i = 0; i < 100; ++i) m[i] = i;
    return m;
}();

template <class Map> void check() {
    using K = typename Map::key_type;
    using V = typename Map::mapped_type;
    std::mt19937_64 rng(71);
    Map m;
    std::map<K, V> ref;
    std::vector<K> keys{0, K(-1), std::numeric_limits<K>::min(), std::numeric_limits<K>::max()};
    for (int i = 1; i <= 500; ++i) {
        keys.push_back(K(rng()));
        keys.push_back(K(std::uint64_t(i) << (sizeof(K) == 4 ? 20 : 48)));
    }

    auto compare = [&](const Map& a) {
        assert(a.size() == int(ref.size()) && a.empty() == ref.empty());
        assert((std::map<K, V>(a.begin(), a.end()) == ref));
        for (auto [k, v] : ref) {
            auto it = a.find(k);
            assert(it != a.end() && it->first == k && it->second == v);
        }
    };
    for (K k : keys) {
        ++m[k];
        ++ref[k];
    }
    compare(m);
    for (int i = 0; i < 30000; ++i) {
        K k = keys[rng() % keys.size()];
        V v = rng() % 10000;
        switch (rng() % 6) {
            case 0: m[k] += v; ref[k] += v; break;
            case 1: assert(m.erase(k) == bool(ref.erase(k))); break;
            case 2: assert(m.insert({k, v}).second == ref.insert({k, v}).second); break;
            case 3: assert(m.insert_or_assign(k, v).second == ref.insert_or_assign(k, v).second); break;
            case 4: assert(m.try_emplace(k, v).first->second == ref.try_emplace(k, v).first->second); break;
            case 5: m.reserve(rng() % 1500); break;
        }
        assert(m.contains(k) == ref.contains(k) && m.count(k) == int(ref.count(k)));
        assert(m.get(k, -1) == (ref.contains(k) ? ref.at(k) : -1));
        assert((m.find(k) == m.end()) == !ref.contains(k));
        assert(m.size() == int(ref.size()));
        if (i % 500 == 0) compare(m);
    }
    for (auto& [k, v] : m) ++v, ++ref.at(k);
    Map copy = m;
    m.clear();
    assert(m.empty() && m.begin() == m.end());
    m = copy;
    Map moved = std::move(copy);
    compare(moved);
    assert(copy.empty());
    copy[0] = 1;
    compare(m);
    for (K k : keys) assert(m.erase(k) == bool(ref.erase(k)));
    compare(m);
}

int main() {
    for (int i = 0; i < 100; ++i) assert(global.get(i, -1) == i);
    check<HashMapInt<>>();
    check<HashMapll<>>();
    check<HashMap<unsigned long long, int>>();

    HashMapll<std::string> words;
    for (int i = 0; i < 4; ++i) words.try_emplace(i, 40, 'a' + i);
    words.try_emplace(4, words[1]);
    assert(words.get(4) == std::string(40, 'b'));
    HashMapInt<std::unique_ptr<int>> ptrs;
    for (int i = 0; i < 100; ++i) ptrs[i] = std::make_unique<int>(i);
    for (int i = 0; i < 100; i += 2) ptrs.erase(i);
    for (int i = 1; i < 100; i += 2) assert(*ptrs.find(i)->second == i);

    long long a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
