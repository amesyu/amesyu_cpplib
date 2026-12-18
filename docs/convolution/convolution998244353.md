---
title: "998244353 専用の高速畳み込み (radix-4 NTT)"
documentation_of: //src/convolution/convolution998244353.hpp
---

`convolution998244353(a, b)` は次数の低い順に並べた係数列を受け取り、積の係数を 998244353 で割った余りを返します。専用版を使うときはこの関数を直接呼びます。他の法には [汎用の convolution](Convolution.hpp.html) を使えます。

- 引数は同じ型の `std::vector<T>` です。`T` には `ModInt<998244353>` または 998244352 を表せる整数型を指定できます。負の係数も扱えます。
- 戻り値も `std::vector<T>` で、各係数は 0 以上 998244353 未満です。片方が空なら空列を返します。
- 空でない場合、出力長 `L = a.size() + b.size() - 1` は **2²³ 以下** が必要です。時間 O(L log L)、追加空間 O(L) です。

## 使用例

```cpp
#include "src/convolution/convolution998244353.hpp"

int main() {
    std::vector<int> a{1, -2}, b{3, 4};
    auto c = convolution998244353(a, b);
    assert((c == std::vector<int>{3, 998244351, 998244345}));

    using mint = ModInt<998244353>;
    std::vector<mint> f{1, 2, 3};
    auto square = convolution998244353(f, f);
    assert((square == std::vector<mint>{1, 4, 10, 12, 9}));
}
```

## 高速化の仕組み

NTT の 2 段をまとめて処理し、順変換の出力をそのまま逆変換に渡せる順序で保持します。回転因子の比はコンパイル時に計算します。法の 4 倍が 32 ビットに収まるため、係数を 32 ビットで保持し、乗算には Montgomery 積を使います。同じ配列を両方の引数に渡すと、順変換の結果を再利用します。

短い側が 32 項以下の場合は直接積を計算します。最大 18 項の積を 64 ビット符号なし整数に足し合わせてから剰余を取ります。
