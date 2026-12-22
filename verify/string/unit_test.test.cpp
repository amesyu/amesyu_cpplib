#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include <cassert>
#include <bits/stdc++.h>
#include "../../src/string/RunLengthEncoding.hpp"
#include "../../src/string/PrefixFunction.hpp"

int main() {
    std::mt19937 rng(3);
    assert(RunLengthEncoding("").empty());
    char buffer[] = "ababa\0z";
    char* text = buffer;
    const char* view = buffer;
    const std::vector<int> expected{0, 0, 1, 2, 3};
    assert(prefix_function("ababa") == expected && prefix_function(view) == expected);
    assert(prefix_function(buffer) == expected && prefix_function(text) == expected);
    assert(rle(buffer) == rle("ababa") && RunLengthEncoding(text) == rle(view));
    std::vector<int> values{2, 2, -1, 2, 2};
    assert((rle(values) == std::vector<std::pair<int, int>>{{2, 2}, {-1, 1}, {2, 2}}));
    assert(RunLengthEncoding(values) == rle(values));
    assert((prefix_function(values) == std::vector<int>{0, 1, 0, 1, 2}));
    for (int it = 0; it < 1000; ++it) {
        int n = rng() % 30;
        std::string s(n, 'a');
        for (auto& c : s) c = 'a' + rng() % 3;
        auto r = RunLengthEncoding(s);
        std::string t;
        for (int i = 0; i < (int)r.size(); ++i) {
            assert(r[i].second >= 1);
            if (i) assert(r[i - 1].first != r[i].first);
            t += std::string(r[i].second, r[i].first);
        }
        assert(s == t);
        assert(rle(s.c_str()) == r);
        auto prefix = prefix_function(s);
        assert(int(prefix.size()) == n);
        for (int end = 0; end < n; ++end) {
            int length = end;
            while (length && s.compare(0, length, s, end + 1 - length, length)) --length;
            assert(prefix[end] == length);
        }
    }
    long long a, b;
    std::cin >> a >> b;
    std::cout << a + b << '\n';
}
