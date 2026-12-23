---
title: "RollbackMo"
documentation_of: //src/data-structure/RollbackMo.hpp
---

要素の追加はできても削除が難しい区間クエリをオフラインで処理します。

## コンストラクタ

```cpp
RollbackMo mo(int N)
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

## run(add, reset, snapshot, rollback, answer), run(add_left, add_right, reset, snapshot, rollback, answer)

```cpp
void mo.run(Add add, Reset reset, Snapshot snapshot, Rollback rollback, Answer answer)
void mo.run(AL add_left, AR add_right, Reset reset, Snapshot snapshot, Rollback rollback, Answer answer)
```

登録したクエリを一括処理します。左右で追加処理が異なる場合は第 $2$ 形式を使います。

| 関数 | 呼ばれるとき |
| --- | --- |
| `add_left(i)` / `add_right(i)` | 区間の左端 / 右端に要素 $i$ を加えるとき |
| `reset()` | 状態を空区間に戻すとき |
| `snapshot()` | 現在の状態を保存するとき（保存は同時に $1$ つだけ） |
| `rollback()` | 保存した状態に戻すとき |
| `answer(id)` | 現在の区間が登録順で `id` 番目（0-indexed）のクエリの区間に一致したとき |

**制約**

- `rollback()` で最後の `snapshot()` の状態に戻せる
- 同じ状態への繰り返しの巻き戻しにも対応する

**計算量**

- クエリ数を $Q$、要素追加と `reset()` $1$ 回の時間の上限をそれぞれ $C,R$ とする
- `snapshot()`、`rollback()`、`answer(id)` の実行時間の総和を $S$ とすると $O(Q\log Q+C(N\sqrt Q+Q)+R\sqrt Q+S)$ 時間
- 要素の追加は $O(N\sqrt Q+Q)$ 回
- `reset()` は $O(\sqrt Q)$ 回
- `snapshot()` は高々 $Q+1$ 回
- `rollback()` と `answer(id)` はそれぞれ $Q$ 回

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
