#define PROBLEM "https://judge.yosupo.jp/problem/associative_array"
#include "../../src/data-structure/HashMap.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    std::cin >> q;
    HashMapll<> a(q);
    while (q--) {
        int type;
        long long key;
        std::cin >> type >> key;
        if (type == 0) {
            long long value;
            std::cin >> value;
            a[key] = value;
        } else {
            std::cout << a.get(key) << '\n';
        }
    }
}
