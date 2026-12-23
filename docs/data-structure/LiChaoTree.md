---
title: "LiChaoTree"
documentation_of: //src/data-structure/LiChaoTree.hpp
---

直線と線分の集合に対する最小値を管理します。登録する異なる座標の数を $M$ とします。

## コンストラクタ

```cpp
LiChaoTree<T> tree(std::vector<T> x)
```

問い合わせに使う全 $x$ 座標を登録します。

**制約**

- 入力座標数は $0 \le N \le 10^8$
- 重複を許す

**計算量**

- 入力座標数を $N$ として $\Theta(N\log N)$ 時間、$\Theta(N)$ 空間

## add_line(a, b), add_segment(l, r, a, b)

```cpp
void tree.add_line(T a, T b)
void tree.add_segment(T l, T r, T a, T b)
```

直線 $y=ax+b$ を `add_line(a, b)` は全域に、`add_segment(l, r, a, b)` は $[l,r)$ に追加します。

**制約**

- `add_segment(l, r, a, b)` では $l \le r$
- 端点自体は未登録でもよい

**計算量**

- `add_line(a, b)` は $\Theta(\log M)$ 時間
- `add_segment(l, r, a, b)` は $O(\log^2 M)$ 時間

## query(x)

```cpp
T tree.query(T x)
```

座標 $x$ での最小値を返します。候補がなければ型の最大値を返します。

**制約**

- `query(x)` の $x$ は構築時に渡した座標のいずれか
- 取得する最小値が `T` に収まる

**計算量**

- $\Theta(\log M)$ 時間

## 使用例

```cpp
#include "src/data-structure/LiChaoTree.hpp"

int main() {
    LiChaoTree<> t({-1, 0, 5});
    t.add_line(2, 1);
    t.add_segment(0, 5, 0, -4);
    assert(t.query(0) == -4 && t.query(5) == 11);
}
```
