#define PROBLEM "https://judge.yosupo.jp/problem/longest_increasing_subsequence"
#include "../../src/technique/LIS.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int size;
    std::cin >> size;
    std::vector<int> values(size);
    for (int& value : values) std::cin >> value;
    auto indices = lis(values);
    std::cout << indices.size() << '\n';
    for (int index : indices) std::cout << index << ' ';
    std::cout << '\n';
}
