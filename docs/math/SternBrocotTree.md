---
title: "Stern-Brocot Tree (正の既約分数, 経路は L / R のランレングス圧縮)"
documentation_of: //src/math/SternBrocotTree.hpp
---

正の分数 a/b に対し `encode(a, b)` は根 1/1 からの経路を方向と回数の組に圧縮します。`decode(path)` で既約分数に戻せます。`lca` は共通祖先、`ancestor(x, depth)` は指定した深さの祖先を返します。深さが足りなければ `std::nullopt` です。

## 使用例

```cpp
#include "src/math/SternBrocotTree.hpp"

int main() {
    using SB = SternBrocotTree;
    auto path = SB::encode(6, 4);
    assert((SB::decode(path) == SB::Fraction{3, 2}));
    assert((SB::ancestor({3, 2}, 0).value() == SB::Fraction{1, 1}));
}
```
