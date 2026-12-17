---
title: "Erasable Priority Queue (削除可能優先度付きキュー)"
documentation_of: //src/data-structure/ExtPriorityQueue.hpp
---

`push(x)` で追加し、`erase(x)` で存在する値を 1 個削除します。`top()` と `pop()` は既定では最大値が対象です。削除は遅延処理され、一連の操作は 1 回あたり償却 O(log n) です。

## 使用例

```cpp
#include "src/data-structure/ExtPriorityQueue.hpp"

int main() {
    ExPriorityQueue<int> q;
    q.push(2);
    q.push(7);
    q.erase(7);
    assert(q.top() == 2);
}
```
