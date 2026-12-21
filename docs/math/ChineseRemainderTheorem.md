---
title: "ChineseRemainderTheorem"
documentation_of: //src/math/ChineseRemainderTheorem.hpp
---

## ChineseRem

```cpp
std::pair<long long, long long> ChineseRem(const std::vector<long long>& b,
                                           const std::vector<long long>& m)
```

すべての $i$ で $x \equiv b_i \pmod{m_i}$ を満たす最小の非負整数と、法の最小公倍数を組にして返します。解がなければ `{0, -1}` を、入力が空の場合は `{0, 1}` を返します。負の余りや互いに素でない法も扱えます。

**制約**

- `b` と `m` の長さはともに $N$
- $0 \le N \le 10^8$
- すべての $0 \le i < N$ で $1 \le m_i$
- すべての法の最小公倍数が `long long` に収まる

**計算量**

- 法の最大値を $M$ とすると $2 \le M$ の場合は $O(N\log M)$ 時間
- すべての法が 1 の場合は $\Theta(N)$ 時間

## 使用例

```cpp
#include "src/math/ChineseRemainderTheorem.hpp"

int main() {
    auto [x, mod] = ChineseRem({2, 3}, {3, 5});
    assert(x == 8 && mod == 15);
}
```

## 参考

- [drken1215/algorithm の中国剰余定理の実装](https://github.com/drken1215/algorithm/blob/master/tests/OtherAlgorithmExamples/NumberTheory/chinese_reminder_theorem.cpp)（CC0 1.0）を一部改変して使用しています。
- [drken による中国剰余定理の解説](https://qiita.com/drken/items/ae02240cd1f8edfc86fd)
