#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/string/AhoCorasick.hpp"
#include "../../src/string/Eertree.hpp"
#include "../../src/string/SuffixArray.hpp"
#include "../../src/string/Manacher.hpp"
#include "../../src/string/ZAlgorithm.hpp"
#include "../../src/string/WildcardPatternMatching.hpp"
using namespace std;

void test() {
    mt19937 rng(91);
    for (int n = 0; n <= 110; ++n) {
        string s;
        for (int i = 0; i < n; ++i) s += char('a' + rng() % 3);
        auto sa = suffix_array(s), lcp = lcp_array(s, sa), z = z_algorithm(s), pal = manacher(s);
        Eertree tree(s);
        map<string, int> freq;
        int total = 0;
        for (int i = 0; i < n; ++i) {
            if (i) {
                auto a = s.substr(sa[i - 1]), b = s.substr(sa[i]);
                assert(a < b &&
                       lcp[i - 1] ==
                           int(mismatch(a.begin(), a.end(), b.begin(), b.end()).first - a.begin()));
            }
            int k = 0;
            while (i + k < n && s[k] == s[i + k]) ++k;
            assert(z[i] == k);
            for (int j = i; j < n; ++j) {
                string t = s.substr(i, j - i + 1);
                bool palindrome = equal(t.begin(), t.end(), t.rbegin());
                assert((pal[i + j] >= j - i + 1) == palindrome);
                if (palindrome) {
                    ++freq[t];
                    ++total;
                }
            }
        }
        assert(tree.size() == int(freq.size()));
        auto cnt = tree.counts();
        assert(accumulate(cnt.begin() + 2, cnt.end(), 0) == total);
        AhoCorasick ac;
        Trie trie;
        for (auto& [t, f] : freq) {
            ac.add(t);
            trie.insert(t);
        }
        ac.add("");
        ac.build();
        auto counts = ac.count(s);
        int j = 0;
        for (auto& [t, f] : freq) assert(counts[j++] == f && trie.count(t) == 1);
        assert(counts.back() == n + 1 && trie.prefix_count("") == tree.size());
        string p = s.substr(0, n / 2);
        for (char& c : p)
            if (rng() % 3 == 0) c = '?';
        for (char& c : s)
            if (rng() % 3 == 0) c = '?';
        auto matches = wildcard_pattern_matching(s, p);
        for (int i = 0; i <= n - int(p.size()); ++i) {
            bool ok = true;
            for (int k = 0; k < int(p.size()); ++k)
                if (s[i + k] != '?' && p[k] != '?' && s[i + k] != p[k]) ok = false;
            assert(matches[i] == ok);
        }
    }
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
