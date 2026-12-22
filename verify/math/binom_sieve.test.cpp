#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/math/BinomPrefixSum.hpp"
#include "../../src/math/SegmentedSieve.hpp"
using namespace std;

void test_binom() {
    static_assert(!is_constructible_v<BinomArbitraryMod, int>);
    constexpr int limit = 75;
    vector<int> moduli{256, 729, 3600, 510510, 998244353, 1000000000, INT_MAX};
    for (int modulus = 1; modulus <= 100; ++modulus) moduli.push_back(modulus);
    for (int modulus : moduli) {
        BinomArbitraryMod binom(limit, modulus);
        vector<vector<int>> expected(limit + 1, vector<int>(limit + 1));
        for (int row = 0; row <= limit; ++row) {
            expected[row][0] = 1 % modulus;
            for (int column = 1; column <= row; ++column)
                expected[row][column] = (0LL + expected[row - 1][column - 1] + expected[row - 1][column]) % modulus;
            assert(binom.get(row, -1) == 0 && binom.get(row, row + 1) == 0);
            for (int column = 0; column <= row; ++column)
                assert(binom.get(row, column) == expected[row][column]);
        }
        for (int block : {0, 1, 5, 13, 100}) {
            BinomPrefixSum prefix(limit, modulus, block);
            for (int row = limit; row >= 0; --row) {
                long long total = 0;
                assert(prefix.sum(row, -1) == 0);
                for (int column = 0; column <= row; ++column) {
                    total = (total + expected[row][column]) % modulus;
                    assert(prefix.sum(row, column) == total);
                }
                assert(prefix.sum(row, INT_MAX) == total);
            }
        }
    }
    assert(BinomPrefixSum(0).sum(0, 0) == 1);
    for (int modulus : {1, 2, 3, 8, 9, 16, 27, 125, 720720, 999983}) {
        BinomArbitraryMod binom(LLONG_MAX, modulus);
        assert(binom.get(LLONG_MAX, 0) == 1 % modulus);
        assert(binom.get(LLONG_MAX, 1) == LLONG_MAX % modulus);
        assert(binom.get(LLONG_MAX, LLONG_MAX - 2) == LLONG_MAX % modulus * (LLONG_MAX / 2 % modulus) % modulus);
        constexpr long long row = 1000000000000000000LL, column = 123456789123456789LL;
        assert(binom.get(row, column) == (binom.get(row - 1, column - 1) + binom.get(row - 1, column)) % modulus);
    }
}

void test_sieves() {
    Eratosthenes reference(100000);
    assert(enumerate_primes(100000) == reference.primes());
    assert(enumerate_primes(0).empty() && enumerate_primes(1).empty());
    assert(SegmentedSieve(0, 0).primes().empty());
    mt19937 random(442);
    for (int trial = 0; trial < 300; ++trial) {
        int left = trial ? random() % 99000 : 0;
        int right = left + random() % 1000;
        SegmentedSieve sieve(left, right);
        vector<long long> expected;
        for (int value = left; value < right; ++value) {
            if (reference.isPrime(value)) expected.push_back(value);
            assert(sieve.isPrime(value) == reference.isPrime(value));
        }
        assert(sieve.primes() == expected);
    }
    constexpr long long square = 999983LL * 999983;
    SegmentedSieve sieve(square - 100, square + 1);
    for (long long value = square - 100; value <= square; ++value) {
        bool prime = true;
        for (long long divisor = 2; divisor * divisor <= value && prime; ++divisor)
            prime = value % divisor != 0;
        assert(sieve.isPrime(value) == prime);
    }
}

int main() {
    test_binom();
    test_sieves();
    long long left, right;
    cin >> left >> right;
    cout << left + right << '\n';
}
