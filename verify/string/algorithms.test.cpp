#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/string/AhoCorasick.hpp"
#include "../../src/string/Eertree.hpp"
#include "../../src/string/RollingHash.hpp"
#include "../../src/string/SuffixArray.hpp"
#include "../../src/string/Manacher.hpp"
#include "../../src/string/ZAlgorithm.hpp"
#include "../../src/string/WildcardPatternMatching.hpp"
using namespace std;

void test_transitions() {
    mt19937 random(191);
    string alphabet;
    for (int code = 0; code < 256; ++code) alphabet.push_back(char(code));
    shuffle(alphabet.begin(), alphabet.end(), random);
    Trie trie;
    Eertree tree;
    AhoCorasick ac;
    assert(trie.insert("") == 0 && trie.count("") == 1);
    for (char symbol : alphabet) {
        string word(1, symbol);
        assert(trie.find(word) == -1);
        int terminal = trie.insert(word);
        assert(trie.insert(word) == terminal);
        trie.insert(word + word);
        ac.add(word);
        int palindrome = tree.add(symbol);
        assert(tree[palindrome].len == 1 && tree[0].next.at(symbol) == palindrome);
    }
    assert(trie.size() == 769 && tree.size() == 256);
    assert(tree[0].next.size() == 256 && tree[1].next.empty());
    assert(is_sorted(tree[0].next.begin(), tree[0].next.end()));
    for (char symbol : alphabet) {
        string word(1, symbol);
        assert(trie.count(word) == 2 && trie.prefix_count(word) == 3);
        assert(trie.count(word + word) == 1);
        assert(tree[0].next.contains(symbol) && tree[0].next.count(symbol) == 1);
    }
    ac.build();
    assert(ac.count(alphabet + alphabet) == vector<int>(256, 2));
}

void test_rolling_hash() {
    static_assert(RollingHash::MOD == (1LL << 61) - 1);
    assert(RollingHash().get(0, 0) == 0);
    long long base = RollingHash::base();
    assert(256 < base && base < RollingHash::MOD - 1);
    string bytes;
    for (int code = 0; code < 256; ++code) bytes.push_back(char(code));
    mt19937 random(192);
    shuffle(bytes.begin(), bytes.end(), random);
    RollingHash hash(bytes), doubled(bytes + bytes);
    RollingHash slice(string_view(bytes).substr(1, 200));
    assert(slice.size() == 200 && slice.get(0, 200) == hash.get(1, 201));
    for (int left = 0; left <= hash.size(); ++left) {
        long long expected = 0;
        for (int right = left; right <= hash.size(); ++right) {
            assert(hash.get(left, right) == expected);
            assert(doubled.get(hash.size() + left, hash.size() + right) == expected);
            if (right < hash.size())
                expected = (__int128_t(expected) * base + static_cast<unsigned char>(bytes[right]) + 1)
                           % RollingHash::MOD;
        }
    }
}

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
        for (const auto& [palindrome, occurrences] : freq) {
            int length = palindrome.size();
            int vertex = length % 2 ? 0 : 1;
            for (int index = (length - 1) / 2; index >= 0; --index)
                vertex = tree[vertex].next.at(palindrome[index]);
            assert(tree[vertex].len == length && cnt[vertex] == occurrences);
        }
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
    test_transitions();
    test_rolling_hash();
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
