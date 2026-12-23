---
title: "InteractiveJudge"
documentation_of: //src/interactive/InteractiveJudge.hpp
---

`cout << run_interactive(judge, solve) << endl;` で標準入力を隠しデータとして渡し、判定だけを標準出力に表示できます。質問や応答の形式、質問回数の上限は問題に合わせて `judge(is, os, secret)` に書きます。

| 関数 | `is` から読むもの | `os` へ書くもの | 戻り値 |
| --- | --- | --- | --- |
| `judge(is, os, secret)` | 解答側の質問、最終回答 | 初期情報、質問への応答 | 判定コード (`int`) |
| `solve(is, os)` | 初期情報、ジャッジの応答 | 質問、最終回答 | `void` |

`secret` はジャッジだけが読む `std::istream&` です。既定は `std::cin` です。`run_interactive(judge, solve, secret)` の第 $3$ 引数には `std::ifstream` や `std::istringstream` も渡せます。

**制約**

- 質問と応答を渡す前に `std::endl` または `std::flush` で出力を確定する
- `judge(is, os, secret)` と `solve(is, os)` は受け取った入出力ストリームを使う

## 使用例

ジャッジは配列の長さ $n$ を送り、`query i` に対して $i$ 番目（1-indexed）の値を返します。質問は $n$ 回までで、解答側は `answer s` で配列の合計を答えます。

```cpp
#include "src/interactive/InteractiveJudge.hpp"
using namespace std;
using namespace interactive;

int main() {
    auto judge = [&](istream& is, ostream& os, istream& secret) {
        int n;
        if (!(secret >> n) || n < 0) return WA;
        vector<int> a(n);
        for (int& x : a) if (!(secret >> x)) return WA;
        os << n << endl;

        int count = 0;
        string type;
        while (is >> type) {
            if (type == "query") {
                if (count == n) return QLE;
                ++count;
                int i;
                if (!(is >> i) || i < 1 || i > n) return WA;
                os << a[i - 1] << endl;
            } else if (type == "answer") {
                long long s;
                if (!(is >> s)) return WA;
                return s == accumulate(a.begin(), a.end(), 0LL) ? AC : WA;
            } else {
                return WA;
            }
        }
        return WA;
    };

    auto solve = [&](istream& is, ostream& os) {
        int n;
        if (!(is >> n)) return;
        long long sum = 0;
        for (int i = 1; i <= n; ++i) {
            os << "query " << i << endl;
            int x;
            if (!(is >> x)) return;
            sum += x;
        }
        os << "answer " << sum << endl;
    };

    cout << run_interactive(judge, solve) << endl;
}
```

**入力例**

```text
3
7 -1 2
```

**出力例**

```text
AC
```

## 判定と入出力

提出時は `solve(cin, cout);` を呼び出します。ローカル実行時も `solve(is, os)` の中では必ず引数の `is` と `os` を使ってください。

`run_interactive(judge, solve, secret)` の戻り値は `interactive::Verdict` です。`cout` に出力すると判定名になり、`verdict == interactive::AC` や `verdict.code` で数値を確認できます。次の定数はすべて `int` なので、同じラムダ内で `return 1;` と `return QLE;` を併用できます。

| 定数 | 値 | 意味 |
| --- | --- | --- |
| `interactive::AC` | $0$ | 正解 |
| `interactive::WA` | $1$ | 誤答、形式違反など |
| `interactive::QLE` | $2$ | 質問回数の上限超過 |
| `interactive::IDLE` | $3$ | やり取りできるデータがなく、両者が相手の入力待ちになった |

- 片方が応答を待つ前に `std::endl` または `std::flush` で出力を送ってください。改行だけでは送信されません。双方が入力待ちになると読み込みは EOF になり、最終判定は `IDLE` になります。
- 片方が正常終了すると、残りの出力を送ってから相手に EOF を伝えます。読み込みに失敗したら関数から戻るようにしてください。
- `solve(is, os)` は別スレッドで動きます。どちらかが例外を投げると相手への出力を閉じ、両者の終了後に例外を呼び出し元に伝えます。無限ループの強制停止や実行時間の計測は行いません。

## 従来の InteractiveJudge

`InteractiveJudge<int> io(limit, is, os);` も引き続き使用できます。`io.ask(args...)` は `?` に続けて空白区切りの質問を送信して応答を $1$ つ読み、`io.answer(args...)` は `!` に続けて最終回答を送ります。引数を省略すると `?` または `!` だけを送ります。

`InteractiveJudge<int> io(limit, handler);` では質問の引数部分を文字列として `handler` に渡します。質問数は `io.count()`、回答は `io.submitted()` で取得できます。
