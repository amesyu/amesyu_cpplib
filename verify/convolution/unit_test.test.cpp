#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/convolution/AndConvolution.hpp"
#include "../../src/convolution/OrConvolution.hpp"
#include "../../src/convolution/XorConvolution.hpp"
#include "../../src/convolution/MinPlusConvolution.hpp"
#include "../../src/convolution/FormalPowerSeries.hpp"
#include "../../src/convolution/SparseFPSPow.hpp"
using namespace std;

void test() {
    mt19937 rng(12);
    using Mint = ModInt<998244353>;
    using FPS = FormalPowerSeries<Mint>;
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
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
