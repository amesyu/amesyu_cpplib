---
title: "対話問題のローカル実行 (ジャッジと解答を istream / ostream でつなぐ)"
documentation_of: //src/interactive/InteractiveJudge.hpp
---

解答を `solve(std::istream& in, std::ostream& out)`、ジャッジを `judge(std::istream& in, std::ostream& out, std::istream& secret)` の形で書きます。提出時は `solve(std::cin, std::cout)` を呼ぶだけなので、提出用のコードを書き換える必要はありません。

`run_interactive(solve, judge, secret)` は解答を別スレッドで動かし、ジャッジとパイプでつないで、`judge` の戻り値 (判定結果) を返します。`secret` はジャッジだけが読むテストデータで、ファイルなら `std::ifstream` を渡します。

- 解答・ジャッジの出力は `std::endl` や `std::flush` で flush した時点で相手に届きます。flush を忘れると応答が来ず、`timeout` (既定 5 秒) 後に EOF として扱われ、標準エラーに警告が出ます。
- 片方が終了すると、相手の以降の読み込みは EOF になります。
- `solve` が投げた例外は、`judge` の終了後に呼び出し側へ投げ直します。

## 使用例

最初に N を送り、`? i` には A_i を返し、最後に `! A_1 ... A_N` で答える問題です。質問は N 回までとします。

```cpp
#include "src/interactive/InteractiveJudge.hpp"
using namespace std;

bool judge(istream& in, ostream& out, istream& secret) {
    int n;
    secret >> n;
    vector<long long> a(n);
    for (auto& x : a) secret >> x;
    out << n << endl;
    for (int asked = 0;;) {
        string type;
        if (!(in >> type)) return false;
        if (type == "!") {
            for (auto x : a) {
                long long y;
                if (!(in >> y) || y != x) return false;
            }
            return true;
        }
        int i;
        if (type != "?" || !(in >> i) || ++asked > n || i < 1 || n < i) return false;
        out << a[i - 1] << endl;
    }
}

void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        out << "? " << i + 1 << endl;
        in >> a[i];
    }
    out << "!";
    for (auto x : a) out << ' ' << x;
    out << endl;
}

int main() {
    // 提出時は solve(cin, cout); だけにする.
    istringstream secret("3\n5 -1 7\n");  // ファイルなら ifstream secret("in.txt");
    assert(run_interactive(solve, judge, secret));
}
```
