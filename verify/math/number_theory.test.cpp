#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/math/BabyStepGiantStep.hpp"
#include "../../src/math/EulerPhi.hpp"
#include "../../src/math/PrimeCount.hpp"
#include "../../src/math/Matrix.hpp"
#include "../../src/math/XorBasis.hpp"
#include "../../src/math/SternBrocotTree.hpp"
using namespace std;

void test() {
    auto phi = euler_phi_table(500);
    int primes = 0;
    for (int n = 1; n <= 500; ++n) {
        assert(phi[n] == euler_phi(n));
        if (n > 1 && phi[n] == n - 1) ++primes;
        assert(prime_count(n) == primes);
    }
    assert(prime_count(1000000000) == 50847534);
    for (int m = 1; m <= 60; ++m)
        for (int a = 0; a < m; ++a) {
            vector<int> want(m, -1);
            int b = 1 % m;
            for (int i = 0; want[b] < 0; ++i) {
                want[b] = i;
                b = b * a % m;
            }
            for (int i = 0; i < m; ++i) assert(baby_step_giant_step(a, i, m) == want[i]);
        }
    Matrix<long long> f({{1, 1}, {1, 0}});
    assert(f.pow(10)[0][1] == 55);
    XorBasis<> basis;
    basis.insert(3);
    basis.insert(6);
    assert(basis.contains(5) && basis.max_xor() == 6 && !basis.insert(5));
    using SB = SternBrocotTree;
    for (int a = 1; a <= 80; ++a)
        for (int b = 1; b <= 80; ++b)
            if (gcd(a, b) == 1) {
                SB::Fraction x{a, b};
                assert(SB::decode(SB::encode(a, b)) == x && SB::lca(x, x) == x);
            }
}

int main() {
    test();
    long long a, b;
    cin >> a >> b;
    cout << a + b << '\n';
}
