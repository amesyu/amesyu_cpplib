---
title: "Rollback Mo (削除の代わりにスナップショットへ巻き戻すオフライン区間クエリ)"
documentation_of: //src/data-structure/RollbackMo.hpp
---

要素の追加はできるが削除が難しい区間クエリを、オフラインで O(n√q) 回の追加で処理します。`add(l, r)` で半開区間を登録し、`run(add, reset, snapshot, rollback, answer)` で一括処理します。左右で処理が異なるときは `run(add_left, add_right, reset, snapshot, rollback, answer)` を使います。

| 関数 | 呼ばれる時 |
| --- | --- |
| `add_left(i)` / `add_right(i)` | 区間の左端 / 右端に要素 i を加える |
| `reset()` | 状態を空区間に戻す |
| `snapshot()` | 今の状態を保存する (保存は同時に 1 つだけ) |
| `rollback()` | 保存した状態に戻す |
| `answer(id)` | 今の区間が登録順で id 番目のクエリ |

`rollback` は直前の `snapshot` 以降の変更を取り消すだけなので、変更履歴をスタックに積めば O(変更数) で実装できます。

## 使用例

区間内の (値 × 出現回数) の最大値を求めます。

```cpp
#include "src/data-structure/RollbackMo.hpp"

int main() {
    std::vector<int> a{1, 2, 1, 3, 1};
    RollbackMo mo(a.size());
    mo.add(0, 5);
    mo.add(1, 4);
    std::vector<long long> cnt(4), ans(2);
    long long best = 0, saved = 0;
    std::vector<int> history;
    mo.run([&](int i) { history.push_back(a[i]); best = std::max(best, ++cnt[a[i]] * a[i]); },
           [&] { std::fill(cnt.begin(), cnt.end(), 0); best = 0; history.clear(); },
           [&] { saved = best; history.clear(); },
           [&] {
               for (int x : history) --cnt[x];
               history.clear();
               best = saved;
           },
           [&](int id) { ans[id] = best; });
    assert(ans[0] == 3 && ans[1] == 3);
}
```
