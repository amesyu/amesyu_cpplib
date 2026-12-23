---
title: "SternBrocotTree"
documentation_of: //src/math/SternBrocotTree.hpp
---

`SternBrocotTree` の静的メソッドを使います。`Fraction` は分子と分母の組、`Path` は方向と回数の組の列です。分子と分母の上限を $M$ とします。

## encode(a, b)

```cpp
Path SternBrocotTree::encode(long long a, long long b)
```

根 $1/1$ から正の分数 $a/b$ への経路を圧縮して返します。

**制約**

- $1 \le a,b$

**計算量**

- $\Theta(\log M)$ 時間

## decode(path), range(path)

```cpp
Fraction SternBrocotTree::decode(const Path& path)
std::pair<Fraction, Fraction> SternBrocotTree::range(const Path& path)
```

`decode(path)` は経路に対応する既約分数、`range(path)` はその部分木の左右の境界を返します。

**制約**

- 方向は `L` または `R`
- 回数 $k$ は $0 \le k$
- 復元中の分子・分母とその計算に使う積や和が `long long` に収まる

**計算量**

- 圧縮した経路の区間数を $k$ として $\Theta(k)$ 時間

## lca(x, y), ancestor(x, depth)

```cpp
Fraction SternBrocotTree::lca(Fraction x, Fraction y)
std::optional<Fraction> SternBrocotTree::ancestor(Fraction x, long long depth)
```

`lca(x, y)` は最小共通祖先、`ancestor(x, depth)` は指定した深さの祖先を返します。深さが足りなければ `std::nullopt` を返します。

**制約**

- $x,y$ の分子・分母はすべて正
- `ancestor(x, depth)` では $0 \le \mathrm{depth}$
- 復元中の分子・分母とその計算に使う積や和が `long long` に収まる

**計算量**

- $\Theta(\log M)$ 時間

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
