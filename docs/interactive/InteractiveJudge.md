---
title: "InteractiveJudge"
documentation_of: //src/interactive/InteractiveJudge.hpp
---

`run_interactive(judge, solve, secret)` は、隠しデータを読む入力ストリーム `secret` をジャッジに渡し、解答側との対話を実行して判定を返します。標準入力を使う場合は `cout << run_interactive(judge, solve, cin) << endl;` と書けます。

| 関数 | `is` から読むもの | `os` へ書くもの | 戻り値 |
| --- | --- | --- | --- |
| `judge(is, os, secret)` | 解答側の質問、最終回答 | 初期情報、質問への応答 | 判定コード (`int`) |
| `solve(is, os)` | 初期情報、ジャッジの応答 | 質問、最終回答 | `void` |

第 $3$ 引数の `secret` はジャッジだけが読む `std::istream&` です。`std::cin` のほか、`std::ifstream` や `std::istringstream` も渡せます。省略すると `std::cin` を使います。

質問や応答の形式、質問回数の上限は問題に合わせて `judge(is, os, secret)` に書きます。

**制約**

- 質問と応答を渡す前に `std::endl` または `std::flush` で出力を確定する
- `judge(is, os, secret)` と `solve(is, os)` は受け取った入出力ストリームを使う

## 使用例

ジャッジは配列の長さ $n$ を送り、`query i` に対して $i$ 番目（1-indexed）の値を返します。質問は $n$ 回までで、解答側は `answer s` で配列の合計を答えます。

```cpp
#include "src/interactive/InteractiveJudge.hpp"
using namespace std;
using namespace interactive;

int judge(istream& is, ostream& os, istream& secret) {
    int n;
    if (!(secret >> n) || n < 0) return WA;
    vector<int> a(n);
    for (int& x : a) if (!(secret >> x)) return WA;
    os << n << endl;

    int count = 0;
    string type;
    while (is >> type) {
        if (type == "query") {
            if (++count > n) return QLE;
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
}

void solve(istream& is, ostream& os) {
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
}

int main() {
    istream& in = cin;
    cout << run_interactive(judge, solve, in) << endl;
    // solve(cin, cout);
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

## 使用例(ランダムテスト)

上と同じ問題で、配列の長さと各要素を $1$ 以上 $9$ 以下から選び、$100$ ケースをテストします。すべて正解なら通過件数を、失敗したら最初に失敗した回の番号・判定・入力を出力します。

```cpp
#include "src/interactive/InteractiveJudge.hpp"
#include "src/random/RandomGenerator.hpp"
using namespace std;
using namespace interactive;

void generate(ostream& out, RandomGenerator& rnd) {
    int n = rnd.uniform(1, 10);
    out << n << '\n';
    for (int i = 0; i < n; ++i) {
        out << rnd.uniform(1, 10) << " \n"[i + 1 == n];
    }
}

int judge(istream& is, ostream& os, istream& secret) {
    int n;
    if (!(secret >> n) || n < 0) return WA;
    vector<int> a(n);
    for (int& x : a) if (!(secret >> x)) return WA;
    os << n << endl;

    int count = 0;
    string type;
    while (is >> type) {
        if (type == "query") {
            if (++count > n) return QLE;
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
}

void solve(istream& is, ostream& os) {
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
}

string ordinal(int k) {
    static const string suffix[] = {"th", "st", "nd", "rd"};
    int d = k % 10;
    return to_string(k) + (k / 10 % 10 == 1 || d > 3 ? "th" : suffix[d]);
}

int main() {
    const int interation = 100;
    RandomGenerator rnd(42);
    for (int k = 1; k <= interation; ++k) {
        stringstream secret;
        generate(secret, rnd);
        auto verdict = run_interactive(judge, solve, secret);
        if (verdict != AC) {
            cout << "Failed in " << ordinal(k) << " attempt: Verdict: " << verdict << '\n';
            cout << "-\n" << secret.str() << "-\n";
            return 1;
        }
    }
    cout << "Passed " << interation << " test cases.\n";
}
```

**出力例**

```text
Passed 100 test cases.
```

**失敗時の出力例**

```text
Failed in 1st attempt: Verdict: WA
-
1
6
-
```

## 判定と入出力

提出時は `solve(cin, cout);` を呼び出します。ローカル実行時も `solve(is, os)` の中では必ず引数の `is` と `os` を使ってください。

`run_interactive(judge, solve, secret)` の戻り値は `interactive::Verdict` です。`cout` に出力すると判定名になり、`verdict == interactive::AC` や `verdict.code` で数値を確認できます。次の定数はすべて `int` なので、`judge(is, os, secret)` 内で `return 1;` と `return QLE;` を併用できます。

| 定数 | 値 | 意味 |
| --- | --- | --- |
| `interactive::AC` | $0$ | 正解 |
| `interactive::WA` | $1$ | 誤答、形式違反など |
| `interactive::QLE` | $2$ | 質問回数の上限超過 |
| `interactive::IDLE` | $3$ | やり取りできるデータがなく、両者が相手の入力待ちになった |

- 片方が応答を待つ前に `std::endl` または `std::flush` で出力を送ってください。改行だけでは送信されません。双方が入力待ちになると読み込みは EOF になり、最終判定は `IDLE` になります。
- 片方が正常終了すると、残りの出力を送ってから相手に EOF を伝えます。読み込みに失敗したら関数から戻るようにしてください。
- `solve(is, os)` は別スレッドで動きます。どちらかが例外を投げると相手への出力を閉じ、両者の終了後に例外を呼び出し元に伝えます。無限ループの強制停止や実行時間の計測は行いません。
