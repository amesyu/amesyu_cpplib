---
title: "XOR 基底 (非負整数)"
documentation_of: //src/math/XorBasis.hpp
---

非負整数をビットベクトルとみなし、XOR で生成できる値の基底を管理します。`insert(x)` は次元が増えたとき真を返します。`contains(x)` は表現可能か、`max_xor(x)` は x と生成可能な値との XOR の最大値を返します。各操作はビット幅に比例します。

## 使用例

```cpp
#include "src/math/XorBasis.hpp"

int main() {
    XorBasis<> b;
    b.insert(3);
    b.insert(6);
    assert(b.rank() == 2 && b.contains(5));
    assert(b.max_xor() == 6);
}
```
