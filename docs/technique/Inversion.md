---
title: "Inversion"
documentation_of: //src/technique/Inversion.hpp
---

## inversion

```cpp
long long inversion(const S& a)
long long inversion(const char* a)
```

長さ $N$ の列の転倒数、すなわち $0 \le i < j < N$ かつ $a_j < a_i$ を満たす組 $(i,j)$ の個数を返します。等しい要素の組は数えません。入力は変更しません。

**制約**

- $0 \le N \le 10^8$
- 列の型 `S` は `begin()`、`end()`、`size()` と添字アクセスに対応する
- C 文字列の場合は、最初のヌル文字までの長さを $N$ とする (ヌル文字は含めない)
- 要素をコピー・ソートでき、`<` による同値関係と `==` が一致する

**計算量**

- 座標圧縮と Fenwick Tree を使い、要素の比較・コピー・移動 1 回の時間の上限を $C$ として $O(CN\log(N+1))$ 時間
- 各操作が定数時間の場合は $O(N\log(N+1))$ 時間
- $O(N)$ 追加空間

## 使用例

```cpp
#include "src/technique/Inversion.hpp"

int main() {
    assert(inversion(std::vector<int>{3, 1, 1, 2}) == 3);
    assert(inversion("baba") == 3);
}
```
