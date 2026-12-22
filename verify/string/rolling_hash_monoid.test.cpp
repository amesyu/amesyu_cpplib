#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/string/RollingHashMonoid.hpp"
#include "../../src/segment-tree/SegmentTree.hpp"

using Hash = RollingHashMonoid;
static_assert(monoid::Monoid<Hash>);

void test_concat() {
    assert(Hash::e() == Hash(""));
    assert(Hash('a') == Hash("a"));
    assert(Hash('a') + Hash('b') != Hash('b') + Hash('a'));
    assert(Hash('a').pow(0) == Hash::e());
    assert(Hash::e().pow(LLONG_MAX) == Hash::e());
    assert(RollingHashPrefix().get(0, 0) == Hash::e());
    std::mt19937 random(924);
    std::string text;
    for (int code = 0; code < 256; ++code) text.push_back(char(code));
    std::shuffle(text.begin(), text.end(), random);
    RollingHash original(text);
    RollingHashPrefix prefix(text);
    std::vector<Hash> leaves;
    for (char symbol : text) leaves.emplace_back(symbol);
    segtree<Hash> tree(leaves);
    for (int trial = 0; trial < 1000; ++trial) {
        std::array<int, 4> cuts;
        for (int& pos : cuts) pos = random() % (text.size() + 1);
        std::sort(cuts.begin(), cuts.end());
        auto [left, first, second, right] = cuts;
        Hash head = prefix.get(left, first);
        Hash middle = prefix.get(first, second);
        Hash tail = prefix.get(second, right);
        Hash expected(original.get(left, right), right - left);
        assert((head + middle) + tail == expected);
        assert(head + (middle + tail) == expected);
        assert(Hash::op(Hash::e(), expected) == Hash::op(expected, Hash::e()));
        assert(tree.prod(left, right) == expected);
        int count = random() % 15;
        std::string repeated;
        for (int copy = 0; copy < count; ++copy) repeated.append(text, first, second - first);
        assert(middle.pow(count) == Hash(repeated));
    }
    tree.set(0, Hash("xyz"));
    assert(tree.all_prod() == Hash("xyz" + text.substr(1)));
}

void test_large() {
    std::string text(1'000'003, 'x');
    text.front() = 'y';
    RollingHash original(text);
    RollingHashPrefix prefix(text);
    for (int length : {999'999, 1'000'000, 1'000'001, 1'000'002}) {
        Hash part = Hash('x').pow(length);
        assert(part.size() == length && part.hash() == original.get(1, length + 1));
        assert(prefix.get(1, length + 1) == part);
        assert((Hash('y') + part).hash() == original.get(0, length + 1));
        assert(part.pow(3) == Hash('x').pow(3LL * length));
    }
    constexpr long long copies = 1'000'000'000'000'000'000LL;
    Hash block("abc");
    Hash huge = block.pow(copies);
    assert(huge.size() == 3 * copies);
    assert(huge == block + block.pow(copies - 1));
    huge += huge;
    assert(huge == block.pow(2 * copies));
    Hash longest = Hash('x').pow(LLONG_MAX);
    assert(longest.size() == LLONG_MAX && longest + Hash::e() == longest);
    assert(Hash('x') + Hash('x').pow(LLONG_MAX - 1) == longest);
    try {
        longest += Hash('y');
        assert(false);
    } catch (const std::overflow_error&) {}
    try {
        block.pow(LLONG_MAX);
        assert(false);
    } catch (const std::overflow_error&) {}
}

int main() {
    test_concat();
    test_large();
    long long left, right;
    std::cin >> left >> right;
    std::cout << left + right << '\n';
}
