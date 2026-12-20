# amesyu_cpplib

[![Actions Status](https://github.com/amesyu/amesyu_cpplib/actions/workflows/update.yml/badge.svg)](https://github.com/amesyu/amesyu_cpplib/actions/workflows/update.yml)
[![GitHub Pages](https://img.shields.io/static/v1?label=GitHub+Pages&message=+&color=brightgreen&logo=github)](https://amesyu.github.io/amesyu_cpplib/)
[![License: CC0-1.0](https://img.shields.io/badge/License-CC0_1.0-lightgrey.svg)](https://github.com/amesyu/amesyu_cpplib/blob/main/LICENSE)
[![amesyu](https://img.shields.io/endpoint?url=https%3A%2F%2Fatcoder-badges.now.sh%2Fapi%2Fatcoder%2Fjson%2Famesyu)](https://atcoder.jp/users/amesyu)

競技プログラミング用 C++23 ライブラリです。各ライブラリの使い方と使用例は [GitHub Pages](https://amesyu.github.io/amesyu_cpplib/) から参照できます。

## 構成

- `src/<category>/*.hpp` : ライブラリ本体 (各ファイルは `#include <bits/stdc++.h>` 込みで単体で include 可能)
- `docs/<category>/*.md` は各ヘッダのドキュメントです。
- `verify/<category>/*.test.cpp` : [online-judge-verify-helper](https://github.com/online-judge-tools/verification-helper) による verify
- [TODO.md](TODO.md) : 実装予定と進捗
- [HISTORY.md](HISTORY.md) : 各機能の最終更新日時と commit 履歴 (CI が自動生成)

CI が各ヘッダの `@brief` の直下に、GitHub 上のファイルへの `@link`、最終更新日時の `@date`、更新時の `@commit` を順に書き込みます。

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
