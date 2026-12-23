# amesyu_cpplib

[![Actions Status](https://github.com/amesyu/amesyu_cpplib/actions/workflows/update.yml/badge.svg)](https://github.com/amesyu/amesyu_cpplib/actions/workflows/update.yml)
[![GitHub Pages](https://img.shields.io/static/v1?label=GitHub+Pages&message=+&color=brightgreen&logo=github)](https://amesyu.github.io/amesyu_cpplib/)
[![License: CC0-1.0](https://img.shields.io/badge/License-CC0_1.0-lightgrey.svg)](https://github.com/amesyu/amesyu_cpplib/blob/main/LICENSE)
[![amesyu](https://img.shields.io/endpoint?url=https%3A%2F%2Fatcoder-badges.now.sh%2Fapi%2Fatcoder%2Fjson%2Famesyu)](https://atcoder.jp/users/amesyu)

競技プログラミング用 C++23 ライブラリです。各ライブラリの使い方と使用例は [GitHub Pages](https://amesyu.github.io/amesyu_cpplib/) から参照できます。

## 構成

- `src/<category>/*.hpp` : ライブラリ本体 (各ファイルは `#include <bits/stdc++.h>` 込みで単体で include 可能)
- `docs/<category>/*.md` : 各ヘッダのドキュメント（[Docs の書き方と記入例](docs/docs_template.md)）
- `verify/<category>/*.test.cpp` : [online-judge-verify-helper](https://github.com/online-judge-tools/verification-helper) による verify
- [TODO.md](TODO.md) : 実装予定と進捗
- [HISTORY.md](HISTORY.md) : 各機能の最終更新日時と commit 履歴 (CI が自動生成)

`<category>` は次の基準で分けています。

| カテゴリ | 入れるもの |
| --- | --- |
| `data-structure` | 特定の問題に依存しない汎用のデータ構造 |
| `segment-tree`、`fenwick-tree` | 区間を木で管理するデータ構造 |
| `typical` | データ構造などを組み合わせて、決まった形の典型問題をそのまま解くもの |
| `technique` | 判定や更新の関数を渡して使う、汎用の計算の枠組み |
| `binary-search` | 境界や極値の探索 |
| `graph`、`tree`、`flow` | グラフ（`Doubling` のような遷移を含む）、木、フロー |
| その他 | `math`、`string`、`geometry` など分野ごと。典型問題でも、分野がはっきりしているものはそのカテゴリに入れる |

CI が各ヘッダの `@brief` の直下に、GitHub 上のファイルへの `@link`、最終更新日時の `@date`、更新時の `@commit` を順に書き込みます。

## 制約と計算量の読み方

入力サイズの上限は、空間計算量の式に代入した値が $10^8$ 程度になるよう、有効数字 $1$ 桁で示します。例えば $1$ 次元配列なら $N \le 10^8$ 、 $2$ 次元配列なら $HW \le 10^8$ 、 $O(N\log N)$ 空間の表なら $N \le 5\times 10^6$ が目安です。型やアルゴリズムによる上限がより厳しい場合はそちらを優先します。

`int` が $32$ ビット、`long long` が $64$ ビットの環境を想定しています。必要なメモリは別途確保できるものとします。

特記がない計算量は、入力サイズを固定したときの最悪の場合を表します。固定長の値の演算・コピー・比較は定数時間とします。

- $O$ は上界を表します。
- $\Theta$ は上界と下界が定数倍の範囲で一致することを表します。
- `expected` は乱択に関する平均時間を表します。
- `amortized` は一連の操作の総時間を操作回数で割った値を表します。

例えば [BinarySearch](docs/binary-search/BinarySearch.md) では、探索幅 $N$ に対する判定回数は $\Theta(\log N)$ です。判定 $1$ 回が $O(f(x))$ 時間なら、探索全体は $O(f(x)\log N)$ 時間です。

[SegmentTree](docs/segment-tree/SegmentTree.md) など、モノイド型 `M` を渡すデータ構造では、値を結合する `M::op(a, b)` や単位元を返す `M::e()` などのオラクルを定数時間と仮定します。各オラクルに $O(f(n))$ 時間かかる場合は、記載した時間計算量の上界に $O(f(n))$ を掛けてください。

## ローカルで verify する

```sh
pip install 'setuptools<81' online-judge-verify-helper
ulimit -s unlimited
oj-verify run verify/tree/lca.test.cpp
```

## License

特記のない限り、本ライブラリのソースコード、検証コード、ドキュメントは [CC0 1.0 Universal](LICENSE) で公開しています。出典の明記なしで利用・改変・再配布できます。

第三者の著作物にはそれぞれのライセンスが適用されます。GitHub Pages で使用している verification-helper のテンプレート、CSS、JavaScript については [MIT ライセンスの表示](.verify-helper/docs/static/THIRD_PARTY_NOTICES.txt) を参照してください。

## Credits

最大流・最小費用流・接尾辞配列には [AtCoder Library](https://github.com/atcoder/ac-library) (CC0 1.0) を一部改変して使用しています。

中国剰余定理は [drken1215/algorithm](https://github.com/drken1215/algorithm/blob/master/tests/OtherAlgorithmExamples/NumberTheory/chinese_reminder_theorem.cpp) (CC0 1.0) を一部改変して使用しています。

Heavy-Light Decomposition は [NyaanNyaan/library](https://github.com/NyaanNyaan/library) (CC0 1.0) を参考にしています。

CI (verify / docs のワークフロー) は [lmorinn/library](https://github.com/lmorinn/library) (CC0 1.0) の構成をもとにしています。
