---
title: "対話問題用の入出力 (質問回数制限・ローカル実行対応)"
documentation_of: //src/interactive/InteractiveJudge.hpp
---

`ask(args...)` は先頭に `?` を付けて空白区切りで出力し、フラッシュして応答を 1 つ読みます。`answer(args...)` は `!` を付けて最終回答を送ります。質問回数はコンストラクタで指定した上限以内にしてください。模擬ジャッジには質問の引数部分だけが文字列で渡ります。模擬ジャッジ使用時の `answer` は出力せず、`submitted()` で回答の文字列を取得できます。引数なしの `ask()` / `answer()` は `?` / `!` だけを出力します。

## 使用例

```cpp
#include "src/interactive/InteractiveJudge.hpp"

int main() {
    InteractiveJudge<int> judge(2, [](const std::string& s) {
        return std::stoi(s) * 2;
    });
    int result = judge.ask(7);
    assert(result == 14 && judge.count() == 1);
    judge.answer(result);
    assert(judge.submitted() == "14");
}
```
