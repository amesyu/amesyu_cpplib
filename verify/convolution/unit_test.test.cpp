#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/convolution/Convolution998244353.hpp"
#include "../../src/convolution/AndConvolution.hpp"
#include "../../src/convolution/OrConvolution.hpp"
#include "../../src/convolution/XorConvolution.hpp"
#include "../../src/convolution/MinPlusConvolution.hpp"
#include "../../src/convolution/FormalPowerSeries.hpp"
#include "../../src/convolution/SparseFPSPow.hpp"
using namespace std;

void test_convolution998244353() {
    mt19937 rng(998);
    using Mint = ModInt<998244353>;
    for (int n : {0, 1, 18, 19, 32, 33, 64, 65, 128, 257}) {
        vector<Mint> a(n);
        for (auto& x : a) x = rng();
        assert(convolution998244353(a, a) == convolution(a, a));
        for (int m : {0, 1, 17, 32, 33, 64, 65, 129}) {
            vector<Mint> b(m);
            for (auto& x : b) x = rng();
            assert(convolution998244353(a, b) == convolution(a, b));
        }
    }
    vector<int> minus_one(32, Mint::mod() - 1);
    assert(convolution998244353(minus_one, minus_one)[31] == 32);
    vector<long long> a64{LLONG_MIN, -1, LLONG_MAX};
    vector<Mint> am(a64.begin(), a64.end());
    auto c64 = convolution998244353(a64, a64);
    auto cm = convolution(am, am);
    for (int i = 0; i < int(cm.size()); ++i) assert(c64[i] == cm[i].x);
    vector<unsigned long long> u{ULLONG_MAX};
    auto r = ULLONG_MAX % Mint::mod();
    assert(convolution998244353(u, u)[0] == r * r % Mint::mod());
}

void test() {
    mt19937 rng(12);
    using Mint = ModInt<998244353>;
    using FPS = FormalPowerSeries<Mint>;
    using OtherFPS = FormalPowerSeries<ModInt<17>>;
    assert((OtherFPS{3, 4} * OtherFPS{5, 6} == OtherFPS{15, 4, 7}));
    OtherFPS other{4, 3, 5, 6, 2};
    auto other_root = other.sqrt();
    assert((other_root * other_root).pre(other.size()) == other);
    assert((FPS{0, 0, 1, 1}.sqrt(2) == FPS{0, 1}));
    auto shifted = FPS{0, 0, 4, 4, 1}.sqrt(3);
    assert((shifted == FPS{0, 2, 1} || shifted == FPS{0, -2, -1}));
    assert((FPS{0, 0, 0, 1}.sqrt(2).empty()));
    assert((FPS{0, 0, 0, 0, 1}.sqrt(2) == FPS{0, 0}));
    assert(FPS{}.sqrt(3) == FPS(3));
    assert(FPS{1}.sqrt(0).empty());
    for (int shift = 0; shift <= 8; ++shift) {
        FPS expected(shift + 135);
        for (int index = shift; index < int(expected.size()); ++index) expected[index] = rng();
        expected[shift] = shift + 1;
        auto square = expected * expected;
        for (int precision : {0, 1, 2, 31, 32, 33, 63, 64, 65, 127, 128, 129, 257}) {
            int terms = shift + precision;
            auto root = square.sqrt(terms);
            assert(root == expected.pre(terms) || root == expected.pre(terms) * Mint(-1));
        }
    }
    for (int n : {1, 2, 5, 32, 69, 128, 257}) {
        FPS f(n);
        for (auto& x : f) x = rng();
        f[0] = 1;
        auto inv = (f * f.inv()).pre(n);
        assert(inv == FPS{Mint(1)}.pre(n));
        assert(f.log().exp() == f);
        f[0] = 0;
        assert(f.pow(3) == (f * f * f).pre(n));
        assert(f.pow(3) == sparse_fps_pow(f, 3, n));
        FPS sq = (f * f).pre(n), root = sq.sqrt();
        assert(int(root.size()) == n && (root * root).pre(n) == sq);
        vector<int> a(n), b(n), c(2 * n - 1, INT_MAX);
        for (int i = 0; i < n; ++i) {
            a[i] = rng() % 1000;
            b[i] = i * i;
        }
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) c[i + j] = min(c[i + j], a[i] + b[j]);
        assert(min_plus_convolution(a, b) == c);
        for (int i = 0; i < n; ++i) a[i] = b[i] = -i * i;
        fill(c.begin(), c.end(), INT_MAX);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) c[i + j] = min(c[i + j], a[i] + b[j]);
        assert(min_plus_convolution_concave(a, b) == c);
    }
    assert(FPS{Mint(3)}.sqrt().empty());
    vector<long long> a(64), b(64), x(64), y(64), z(64);
    for (auto& v : a) v = rng() % 100;
    for (auto& v : b) v = rng() % 100;
    for (int i = 0; i < 64; ++i)
        for (int j = 0; j < 64; ++j) {
            x[i & j] += a[i] * b[j];
            y[i | j] += a[i] * b[j];
            z[i ^ j] += a[i] * b[j];
        }
    assert(x == and_convolution(a, b) && y == or_convolution(a, b) && z == xor_convolution(a, b));
}

int main() {
    test_convolution998244353();
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
