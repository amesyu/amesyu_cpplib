---
title: "ExtPriorityQueue"
documentation_of: //src/data-structure/ExtPriorityQueue.hpp
---

`ExtPriorityQueue<T> q` は任意の値を削除できる優先度付きキューです。従来の名前 `ExPriorityQueue<T>` でも使えます。挿入回数を $N$、比較 $1$ 回の時間の上限を $C$ とします。

## push(x), erase(x)

```cpp
void q.push(const T& x)
void q.erase(const T& x)
```

`push(x)` は $x$ を $1$ 個追加し、`erase(x)` は $x$ を $1$ 個削除します。

**制約**

- 挿入回数は $0 \le N \le 10^8$
- `erase(x)` では `x` が $1$ 個以上存在する

**計算量**

- amortized $O(C\log N)$ 時間

## top(), pop()

```cpp
T q.top()
void q.pop()
```

`top()` は最優先の値を返し、`pop()` はそれを $1$ 個削除します。既定では最大値が対象です。

**制約**

- `top()` と `pop()` ではキューが空でない

**計算量**

- amortized $O(C\log N)$ 時間。$1$ 回の操作では $O(CN\log N)$ 時間

## 使用例

```cpp
#include "src/data-structure/ExtPriorityQueue.hpp"

int main() {
    ExtPriorityQueue<int> q;
    q.push(2);
    q.push(7);
    q.erase(7);
    assert(q.top() == 2);
}
```
