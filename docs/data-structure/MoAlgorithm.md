---
title: "MoAlgorithm"
documentation_of: //src/data-structure/MoAlgorithm.hpp
---

区間クエリをオフラインで処理します。

## コンストラクタ

```cpp
MoAlgorithm mo(int N)
```

長さ $N$ の列を対象にします。

**制約**

- $0 \le N \le 10^8$

## add(l, r)

```cpp
int mo.add(int l, int r)
```

区間 $[l,r)$ を登録し、0-indexed の登録番号を返します。

**制約**

- $0 \le l \le r \le N$
- 登録後のクエリ数は $1 \le Q \le 10^8$

**計算量**

- amortized $\Theta(1)$ 時間

## run(add, del, answer), run(add_left, add_right, del_left, del_right, answer)

```cpp
void mo.run(Add add, Del del, Answer answer)
void mo.run(AL add_left, AR add_right, DL del_left, DR del_right, Answer answer)
```

登録したクエリを一括処理します。空区間から始め、追加・削除には要素の添字、回答には登録順の番号が渡ります。左右で処理が異なるときは `run(add_left, add_right, del_left, del_right, answer)` を使います。

**制約**

- 初期状態は空区間
- 各操作が端点の追加・削除に合わせて状態を更新する

**計算量**

- クエリ数を $Q$、各要素の追加・削除と `answer(id)` $1$ 回の時間の上限をそれぞれ $C,A$ とすると、$O(Q\log Q+CN\sqrt Q+AQ)$ 時間

## 使用例

```cpp
#include "src/data-structure/MoAlgorithm.hpp"

int main() {
    std::vector<int> a{3, 1, 4};
    MoAlgorithm mo(3);
    mo.add(1, 3);
    int sum = 0;
    mo.run([&](int i) { sum += a[i]; },
           [&](int i) { sum -= a[i]; },
           [&](int id) { assert(id == 0 && sum == 5); });
}
```
