#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod"
#include "../../src/convolution/convolution998244353.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<int> a(n), b(m);
    for (auto& x : a) std::cin >> x;
    for (auto& x : b) std::cin >> x;
    auto c = convolution998244353(a, b);
    for (int i = 0; i < n + m - 1; ++i)
        std::cout << c[i] << (i + 1 == n + m - 1 ? '\n' : ' ');
}
