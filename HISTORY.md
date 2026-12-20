# History

各機能 (`@brief` を持つファイル) の最終更新日時と commit 履歴です (JST).
このファイルは CI (`.github/workflows/gen-history.yml`) が自動生成します. 手で編集しないでください.

| 機能 | ファイル | 最終更新 | commit |
| --- | --- | --- | --- |
| 整数の二分探索 (ok から ng に向かって最後に真となる点) | [src/binary-search/BinarySearch.hpp](src/binary-search/BinarySearch.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 黄金分割探索 (閉区間上の単峰関数の最小点) | [src/binary-search/GoldenSectionSearch.hpp](src/binary-search/GoldenSectionSearch.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| ソート済み列に対する lower_bound / upper_bound の添字 | [src/binary-search/LowerUpperBound.hpp](src/binary-search/LowerUpperBound.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 三分探索 (閉区間上の単峰関数の最小点) | [src/binary-search/TernarySearch.hpp](src/binary-search/TernarySearch.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| AND Convolution (長さは 2 冪) | [src/convolution/AndConvolution.hpp](src/convolution/AndConvolution.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| NTT 畳み込み (mod は素数, 変換長が mod-1 を割り切ること) | [src/convolution/Convolution.hpp](src/convolution/Convolution.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 998244353 専用の高速畳み込み (radix-4 NTT) | [src/convolution/Convolution998244353.hpp](src/convolution/Convolution998244353.hpp) | 2026-12-19 00:49 | [`56c82dc`](https://github.com/amesyu/amesyu_cpplib/commit/56c82dc607e5e84c48ed6fce75371f6627801155) |
| 形式的冪級数 (NTT 対応の奇素数 mod, 精度 n < mod) | [src/convolution/FormalPowerSeries.hpp](src/convolution/FormalPowerSeries.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Min-plus Convolution (片方が下に凸, または両方が上に凸) | [src/convolution/MinPlusConvolution.hpp](src/convolution/MinPlusConvolution.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| OR Convolution (長さは 2 冪) | [src/convolution/OrConvolution.hpp](src/convolution/OrConvolution.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 疎な形式的冪級数の非負整数乗 (非零項数 k, O(nk)) | [src/convolution/SparseFPSPow.hpp](src/convolution/SparseFPSPow.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| XOR Convolution (Walsh-Hadamard 変換) | [src/convolution/XorConvolution.hpp](src/convolution/XorConvolution.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 部分集合・上位集合のゼータ変換とメビウス変換 | [src/convolution/ZetaMobiusTransform.hpp](src/convolution/ZetaMobiusTransform.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Area of Union of Rectangles (長方形の和集合の面積, O(n log n)) | [src/data-structure/AreaOfUnionOfRectangles.hpp](src/data-structure/AreaOfUnionOfRectangles.hpp) | 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) |
| Bit Vector (rank は O(1), select は O(log n)) | [src/data-structure/BitVector.hpp](src/data-structure/BitVector.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Coordinate Compression (座標圧縮) | [src/data-structure/CompressHelper.hpp](src/data-structure/CompressHelper.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Convex Hull Trick (傾きは広義単調減少, 最小値) | [src/data-structure/ConvexHullTrick.hpp](src/data-structure/ConvexHullTrick.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Cumulative Sum (1D) | [src/data-structure/CumulativeSum.hpp](src/data-structure/CumulativeSum.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 二次元累積和 ([x1,x2) × [y1,y2)) | [src/data-structure/CumulativeSum2D.hpp](src/data-structure/CumulativeSum2D.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Erasable Priority Queue (削除可能優先度付きキュー) | [src/data-structure/ExtPriorityQueue.hpp](src/data-structure/ExtPriorityQueue.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Interval Set (整数の半開区間の和集合、順位・前後の値) | [src/data-structure/IntervalSet.hpp](src/data-structure/IntervalSet.hpp) | 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) |
| Li Chao Tree (座標先読み, 直線・線分追加, 最小値) | [src/data-structure/LiChaoTree.hpp](src/data-structure/LiChaoTree.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Mo's Algorithm (オフライン区間クエリ) | [src/data-structure/MoAlgorithm.hpp](src/data-structure/MoAlgorithm.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Monotone Minima (各行の最左の最小列が広義単調増加) | [src/data-structure/MonotoneMinima.hpp](src/data-structure/MonotoneMinima.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 単調スタック (左右で最も近い, 自分より小さい要素の添字) | [src/data-structure/MonotonicStack.hpp](src/data-structure/MonotonicStack.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Prefix Sum Multiset (Treap) | [src/data-structure/PrefixSumMultiset.hpp](src/data-structure/PrefixSumMultiset.hpp) | 2026-12-18 22:59 | [`ed29fdd`](https://github.com/amesyu/amesyu_cpplib/commit/ed29fdd6f69f006f7bf3020adce8ea2b9aef7090) |
| Range Mex Query (オフライン, O((n+q) log n)) | [src/data-structure/RangeMexQuery.hpp](src/data-structure/RangeMexQuery.hpp) | 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) |
| Rollback Mo (削除の代わりにスナップショットへ巻き戻すオフライン区間クエリ) | [src/data-structure/RollbackMo.hpp](src/data-structure/RollbackMo.hpp) | 2026-12-19 00:11 | [`e43ff2f`](https://github.com/amesyu/amesyu_cpplib/commit/e43ff2fd6282e91b1f8c1cd720a13c3c749b8212) |
| Union Find | [src/data-structure/UnionFind.hpp](src/data-structure/UnionFind.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Wavelet Matrix (座標圧縮付き, クエリ O(log σ)) | [src/data-structure/WaveletMatrix.hpp](src/data-structure/WaveletMatrix.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 重み付き Union Find (ポテンシャル付き, 償却 O(α(n))) | [src/data-structure/WeightedUnionFind.hpp](src/data-structure/WeightedUnionFind.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Dynamic Fenwick Tree (座標の事前登録不要、一点更新・区間和・境界探索) | [src/fenwick-tree/DynamicFenwickTree.hpp](src/fenwick-tree/DynamicFenwickTree.hpp) | 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) |
| Fenwick Tree (Binary Indexed Tree) | [src/fenwick-tree/FenwickTree.hpp](src/fenwick-tree/FenwickTree.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Dinic (最大流) | [src/flow/Dinic.hpp](src/flow/Dinic.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Ford-Fulkerson (整数容量, O(F (V+E))) | [src/flow/FordFulkerson.hpp](src/flow/FordFulkerson.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Min Cost Flow (非負コスト, flow / slope の呼び出しは合計 1 回) | [src/flow/MinCostFlow.hpp](src/flow/MinCostFlow.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 最大流用の残余グラフ | [src/flow/ResidualGraph.hpp](src/flow/ResidualGraph.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 偏角ソート (O(n log n)) | [src/geometry/ArgSort.hpp](src/geometry/ArgSort.hpp) | 2026-12-21 01:34 | [`10b9962`](https://github.com/amesyu/amesyu_cpplib/commit/10b9962e97ee4b7bcb947dafafa757f91df53515) |
| 円 | [src/geometry/Circle.hpp](src/geometry/Circle.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 2 円の共通接線の列挙 (O(1)) | [src/geometry/CommonTangents.hpp](src/geometry/CommonTangents.hpp) | 2026-12-21 01:34 | [`10b9962`](https://github.com/amesyu/amesyu_cpplib/commit/10b9962e97ee4b7bcb947dafafa757f91df53515) |
| 凸包 (反時計回り, O(n log n)) | [src/geometry/ConvexHull.hpp](src/geometry/ConvexHull.hpp) | 2026-12-20 19:07 | [`f2e7c53`](https://github.com/amesyu/amesyu_cpplib/commit/f2e7c5311b308c640f36b653d0ae2e3fcb6755e8) |
| 三角形内の点の個数 (前計算 O(n(n+m) log(m+2)), クエリ O(1)) | [src/geometry/CountPointsInTriangles.hpp](src/geometry/CountPointsInTriangles.hpp) | 2026-12-20 19:07 | [`f2e7c53`](https://github.com/amesyu/amesyu_cpplib/commit/f2e7c5311b308c640f36b653d0ae2e3fcb6755e8) |
| 平面幾何一式 | [src/geometry/Geometry2D.hpp](src/geometry/Geometry2D.hpp) | 2026-12-20 19:07 | [`f2e7c53`](https://github.com/amesyu/amesyu_cpplib/commit/f2e7c5311b308c640f36b653d0ae2e3fcb6755e8) |
| 3 次元の点・ベクトル・平面 | [src/geometry/Geometry3D.hpp](src/geometry/Geometry3D.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 直線・線分・円周の交差判定と交点 | [src/geometry/Intersection.hpp](src/geometry/Intersection.hpp) | 2026-12-18 22:59 | [`ec19782`](https://github.com/amesyu/amesyu_cpplib/commit/ec197821bf4106b07173d1eeb0edc52bdd0d9785) |
| 直線・射影・反射 | [src/geometry/Line.hpp](src/geometry/Line.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 最小包含円 (乱択逐次構築法, 期待 O(n)) | [src/geometry/MinimumEnclosingCircle.hpp](src/geometry/MinimumEnclosingCircle.hpp) | 2026-12-21 01:34 | [`10b9962`](https://github.com/amesyu/amesyu_cpplib/commit/10b9962e97ee4b7bcb947dafafa757f91df53515) |
| 2 次元の点・ベクトル | [src/geometry/Point.hpp](src/geometry/Point.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 多角形 (符号付き面積・内外判定・凸性) | [src/geometry/Polygon.hpp](src/geometry/Polygon.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 回転キャリパー法 (凸多角形の直径, O(n)) | [src/geometry/RotatingCalipers.hpp](src/geometry/RotatingCalipers.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 線分・点との距離 | [src/geometry/Segment.hpp](src/geometry/Segment.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Graph Template | [src/graph/GraphTemplate.hpp](src/graph/GraphTemplate.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Strongly Connected Components (Kosaraju) | [src/graph/SCC.hpp](src/graph/SCC.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 2-SAT | [src/graph/TwoSAT.hpp](src/graph/TwoSAT.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 対話問題のローカル実行と判定 (judge / solve) | [src/interactive/InteractiveJudge.hpp](src/interactive/InteractiveJudge.hpp) | 2026-12-19 01:43 | [`8066aa0`](https://github.com/amesyu/amesyu_cpplib/commit/8066aa0b39a676ec3a2c33c174f44addf23765d7) |
| Baby-step Giant-step (a^x ≡ b mod m の最小の非負解, なければ -1) | [src/math/BabyStepGiantStep.hpp](src/math/BabyStepGiantStep.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Binomial Coefficient (二項係数, 素数 mod) | [src/math/Binom.hpp](src/math/Binom.hpp) | 2026-12-18 23:45 | [`278a296`](https://github.com/amesyu/amesyu_cpplib/commit/278a296c36f91dc82f12abf7c1f2525005b25840) |
| Chinese Remainder Theorem (中国剰余定理) | [src/math/ChineseRemainderTheorem.hpp](src/math/ChineseRemainderTheorem.hpp) | 2026-12-17 16:43 | [`9af20d1`](https://github.com/amesyu/amesyu_cpplib/commit/9af20d166d8f07b32e61071407675798c381533e) |
| Sieve of Eratosthenes (最小素因数テーブル) | [src/math/Eratosthenes.hpp](src/math/Eratosthenes.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| オイラーの φ 関数 | [src/math/EulerPhi.hpp](src/math/EulerPhi.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Floor Sum | [src/math/FloorSum.hpp](src/math/FloorSum.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Math (mod, pow, extended gcd) | [src/math/Math.hpp](src/math/Math.hpp) | 2026-12-17 16:43 | [`9af20d1`](https://github.com/amesyu/amesyu_cpplib/commit/9af20d166d8f07b32e61071407675798c381533e) |
| 行列 (加算・乗算とそれぞれの単位元を指定できる半環) | [src/math/Matrix.hpp](src/math/Matrix.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| ModInt (コンパイル時 mod) | [src/math/ModInt.hpp](src/math/ModInt.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 素数計数関数 π(n) (商ごとの篩, 空間 O(√n)) | [src/math/PrimeCount.hpp](src/math/PrimeCount.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Primitive Root (原始根) | [src/math/PrimitiveRoot.hpp](src/math/PrimitiveRoot.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Stern-Brocot Tree (正の既約分数, 経路は L / R のランレングス圧縮) | [src/math/SternBrocotTree.hpp](src/math/SternBrocotTree.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| XOR 基底 (非負整数) | [src/math/XorBasis.hpp](src/math/XorBasis.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Gcd (区間の最大公約数) | [src/monoid/Gcd.hpp](src/monoid/Gcd.hpp) | 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) |
| Max (区間最大値) | [src/monoid/Max.hpp](src/monoid/Max.hpp) | 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) |
| Min (区間最小値) | [src/monoid/Min.hpp](src/monoid/Min.hpp) | 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) |
| MinCount (区間加算・最小値とその重みの総和) | [src/monoid/MinCount.hpp](src/monoid/MinCount.hpp) | 2026-12-19 00:11 | [`e43ff2f`](https://github.com/amesyu/amesyu_cpplib/commit/e43ff2fd6282e91b1f8c1cd720a13c3c749b8212) |
| モノイドと遅延伝播の作用の型制約 | [src/monoid/Monoid.hpp](src/monoid/Monoid.hpp) | 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) |
| 区間 chmin・chmax・加算・代入と区間最小値・最大値 | [src/monoid/RangeMinMax.hpp](src/monoid/RangeMinMax.hpp) | 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) |
| 区間加算・代入・アフィン変換と区間和 | [src/monoid/RangeSum.hpp](src/monoid/RangeSum.hpp) | 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) |
| Sum (区間和) | [src/monoid/Sum.hpp](src/monoid/Sum.hpp) | 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) |
| Xor (区間 XOR) | [src/monoid/Xor.hpp](src/monoid/Xor.hpp) | 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) |
| 単純グラフ生成 (無向, 木, DAG, 二部, 平面) | [src/random/GraphGenerator.hpp](src/random/GraphGenerator.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Xorshift64 (シード指定可, 乱数区間は [l,r)) | [src/random/RandomGenerator.hpp](src/random/RandomGenerator.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 木の生成 (辺リスト, 頂点ラベルはランダム) | [src/random/TreeGenerator.hpp](src/random/TreeGenerator.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Binary Trie (多重集合, 一括 XOR, 順位, XOR 最小値・最大値) | [src/segment-tree/BinaryTrie.hpp](src/segment-tree/BinaryTrie.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Disjoint Sparse Table | [src/segment-tree/DisjointSparseTable.hpp](src/segment-tree/DisjointSparseTable.hpp) | 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) |
| Dynamic Segment Tree (AVL 木, 一点更新・区間積 O(log N), 空間 O(N)) | [src/segment-tree/DynamicSegmentTree.hpp](src/segment-tree/DynamicSegmentTree.hpp) | 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) |
| Lazy Segment Tree | [src/segment-tree/LazySegmentTree.hpp](src/segment-tree/LazySegmentTree.hpp) | 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) |
| 永続配列 (set は新しい版を返す, get / set は O(log n)) | [src/segment-tree/PersistentArray.hpp](src/segment-tree/PersistentArray.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 永続遅延セグメント木 (set / apply は新しい版を返す) | [src/segment-tree/PersistentLazySegmentTree.hpp](src/segment-tree/PersistentLazySegmentTree.hpp) | 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) |
| 永続セグメント木 (一点更新・区間積, set は新しい版を返す) | [src/segment-tree/PersistentSegmentTree.hpp](src/segment-tree/PersistentSegmentTree.hpp) | 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) |
| Segment Tree | [src/segment-tree/SegmentTree.hpp](src/segment-tree/SegmentTree.hpp) | 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) |
| Sqrt Tree (静的区間積, 構築 O(n log log n), クエリ O(1)) | [src/segment-tree/SqrtTree.hpp](src/segment-tree/SqrtTree.hpp) | 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) |
| Aho-Corasick (複数パターンの出現回数) | [src/string/AhoCorasick.hpp](src/string/AhoCorasick.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Eertree (回文木, 節点 0 と 1 は長さ -1 と 0 の根) | [src/string/Eertree.hpp](src/string/Eertree.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Manacher (中心 i/2 の最長回文の長さ, 2n-1 要素) | [src/string/Manacher.hpp](src/string/Manacher.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Rolling Hash (2 基数) | [src/string/RollingHash.hpp](src/string/RollingHash.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Run Length Encoding | [src/string/RunLengthEncoding.hpp](src/string/RunLengthEncoding.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Suffix Array (SA-IS) / LCP Array | [src/string/SuffixArray.hpp](src/string/SuffixArray.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Trie (重複可, 文字列・接頭辞の個数) | [src/string/Trie.hpp](src/string/Trie.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| ワイルドカード付き文字列照合 (両側の ? に対応, O(n log n)) | [src/string/WildcardPatternMatching.hpp](src/string/WildcardPatternMatching.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Z Algorithm (各接尾辞と全体の最長共通接頭辞長) | [src/string/ZAlgorithm.hpp](src/string/ZAlgorithm.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| ダブリング (k 回の遷移先と遷移に付随するモノイド積) | [src/technique/Doubling.hpp](src/technique/Doubling.hpp) | 2026-12-19 00:11 | [`e43ff2f`](https://github.com/amesyu/amesyu_cpplib/commit/e43ff2fd6282e91b1f8c1cd720a13c3c749b8212) |
| 包除原理 (f(mask) は選んだ集合の共通部分の大きさ) | [src/technique/InclusionExclusion.hpp](src/technique/InclusionExclusion.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| スライド最小値 (比較関数を指定可, O(n)) | [src/technique/SlidingWindow.hpp](src/technique/SlidingWindow.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 尺取り法 (各 l で条件を満たす最長の [l,r) の右端) | [src/technique/TwoPointers.hpp](src/technique/TwoPointers.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Contest Template | [src/template/Template.hpp](src/template/Template.hpp) | 2026-12-19 00:49 | [`56c82dc`](https://github.com/amesyu/amesyu_cpplib/commit/56c82dc607e5e84c48ed6fce75371f6627801155) |
| 補助木 (指定頂点と LCA からなる仮想木, 構築 O(k log k)) | [src/tree/AuxiliaryTree.hpp](src/tree/AuxiliaryTree.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Cartesian Tree (最小値が根) | [src/tree/CartesianTree.hpp](src/tree/CartesianTree.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Euler Tour (部分木を半開区間 [in[v],out[v]) に変換) | [src/tree/EulerTour.hpp](src/tree/EulerTour.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 木の距離頻度表 (最長パス分解と畳み込み, O(n log n)) | [src/tree/FrequencyTableOfTreeDistance.hpp](src/tree/FrequencyTableOfTreeDistance.hpp) | 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) |
| Heavy Light Decomposition (重軽分解) | [src/tree/HeavyLightDecomposition.hpp](src/tree/HeavyLightDecomposition.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Lowest Common Ancestor (Euler Tour + Disjoint Sparse Table) | [src/tree/LowestCommonAncestor.hpp](src/tree/LowestCommonAncestor.hpp) | 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) |
| パス上のモノイド積 (HLD + セグメント木, 非可換対応, O(log² n)) | [src/tree/PathMonoidProduct.hpp](src/tree/PathMonoidProduct.hpp) | 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) |
| 木の頂点和 (Euler Tour + Fenwick Tree, 更新・パス和 O(log n)) | [src/tree/PathSum.hpp](src/tree/PathSum.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| Static Top Tree (木 DP の一点変更・全体再計算 O(log n)) | [src/tree/StaticTopTree.hpp](src/tree/StaticTopTree.hpp) | 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) |
| 部分木の頂点積 (Euler Tour 順, 一点更新・部分木積 O(log n)) | [src/tree/SubtreeProduct.hpp](src/tree/SubtreeProduct.hpp) | 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) |

## 整数の二分探索 (ok から ng に向かって最後に真となる点)

`src/binary-search/BinarySearch.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 黄金分割探索 (閉区間上の単峰関数の最小点)

`src/binary-search/GoldenSectionSearch.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## ソート済み列に対する lower_bound / upper_bound の添字

`src/binary-search/LowerUpperBound.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 三分探索 (閉区間上の単峰関数の最小点)

`src/binary-search/TernarySearch.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## AND Convolution (長さは 2 冪)

`src/convolution/AndConvolution.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## NTT 畳み込み (mod は素数, 変換長が mod-1 を割り切ること)

`src/convolution/Convolution.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |

</details>

## 998244353 専用の高速畳み込み (radix-4 NTT)

`src/convolution/Convolution998244353.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-19 00:49 | [`56c82dc`](https://github.com/amesyu/amesyu_cpplib/commit/56c82dc607e5e84c48ed6fce75371f6627801155) | Capitalize Convolution998244353 and Template header names and update references |
| 2026-12-19 00:21 | [`490569a`](https://github.com/amesyu/amesyu_cpplib/commit/490569a68ef5b411684395eb3d433adb00c6004a) | Add a dedicated radix-4 convolution for modulus 998244353 |

</details>

## 形式的冪級数 (NTT 対応の奇素数 mod, 精度 n < mod)

`src/convolution/FormalPowerSeries.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Min-plus Convolution (片方が下に凸, または両方が上に凸)

`src/convolution/MinPlusConvolution.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## OR Convolution (長さは 2 冪)

`src/convolution/OrConvolution.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 疎な形式的冪級数の非負整数乗 (非零項数 k, O(nk))

`src/convolution/SparseFPSPow.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## XOR Convolution (Walsh-Hadamard 変換)

`src/convolution/XorConvolution.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 部分集合・上位集合のゼータ変換とメビウス変換

`src/convolution/ZetaMobiusTransform.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Area of Union of Rectangles (長方形の和集合の面積, O(n log n))

`src/data-structure/AreaOfUnionOfRectangles.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Bit Vector (rank は O(1), select は O(log n))

`src/data-structure/BitVector.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Coordinate Compression (座標圧縮)

`src/data-structure/CompressHelper.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Convex Hull Trick (傾きは広義単調減少, 最小値)

`src/data-structure/ConvexHullTrick.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Cumulative Sum (1D)

`src/data-structure/CumulativeSum.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 二次元累積和 ([x1,x2) × [y1,y2))

`src/data-structure/CumulativeSum2D.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Erasable Priority Queue (削除可能優先度付きキュー)

`src/data-structure/ExtPriorityQueue.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Interval Set (整数の半開区間の和集合、順位・前後の値)

`src/data-structure/IntervalSet.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) | Add online DynamicFenwickTree and IntervalSet, accelerate segment trees and tree distance counting |

</details>

## Li Chao Tree (座標先読み, 直線・線分追加, 最小値)

`src/data-structure/LiChaoTree.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Mo's Algorithm (オフライン区間クエリ)

`src/data-structure/MoAlgorithm.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Monotone Minima (各行の最左の最小列が広義単調増加)

`src/data-structure/MonotoneMinima.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 単調スタック (左右で最も近い, 自分より小さい要素の添字)

`src/data-structure/MonotonicStack.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Prefix Sum Multiset (Treap)

`src/data-structure/PrefixSumMultiset.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:59 | [`ed29fdd`](https://github.com/amesyu/amesyu_cpplib/commit/ed29fdd6f69f006f7bf3020adce8ea2b9aef7090) | Give PrefixSumMultiset independent owned nodes on copy |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Range Mex Query (オフライン, O((n+q) log n))

`src/data-structure/RangeMexQuery.hpp`

<details><summary>commit 履歴 (4)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) | Add reusable monoids for range sums, extrema, gcd, xor and lazy updates |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Rollback Mo (削除の代わりにスナップショットへ巻き戻すオフライン区間クエリ)

`src/data-structure/RollbackMo.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-19 00:11 | [`e43ff2f`](https://github.com/amesyu/amesyu_cpplib/commit/e43ff2fd6282e91b1f8c1cd720a13c3c749b8212) | Connect interactive judge and solver through streams, add Rollback Mo, port Doubling to monoid types |

</details>

## Union Find

`src/data-structure/UnionFind.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Wavelet Matrix (座標圧縮付き, クエリ O(log σ))

`src/data-structure/WaveletMatrix.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 重み付き Union Find (ポテンシャル付き, 償却 O(α(n)))

`src/data-structure/WeightedUnionFind.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |

</details>

## Dynamic Fenwick Tree (座標の事前登録不要、一点更新・区間和・境界探索)

`src/fenwick-tree/DynamicFenwickTree.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) | Add online DynamicFenwickTree and IntervalSet, accelerate segment trees and tree distance counting |

</details>

## Fenwick Tree (Binary Indexed Tree)

`src/fenwick-tree/FenwickTree.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Dinic (最大流)

`src/flow/Dinic.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Ford-Fulkerson (整数容量, O(F (V+E)))

`src/flow/FordFulkerson.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Min Cost Flow (非負コスト, flow / slope の呼び出しは合計 1 回)

`src/flow/MinCostFlow.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 最大流用の残余グラフ

`src/flow/ResidualGraph.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |

</details>

## 偏角ソート (O(n log n))

`src/geometry/ArgSort.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-21 01:34 | [`10b9962`](https://github.com/amesyu/amesyu_cpplib/commit/10b9962e97ee4b7bcb947dafafa757f91df53515) | Preserve cassert in bundled geometry headers and add CC0 badge |
| 2026-12-20 19:07 | [`f2e7c53`](https://github.com/amesyu/amesyu_cpplib/commit/f2e7c5311b308c640f36b653d0ae2e3fcb6755e8) | Add polar angle sort, triangle point counts, minimum enclosing circle and common tangents |

</details>

## 円

`src/geometry/Circle.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 2 円の共通接線の列挙 (O(1))

`src/geometry/CommonTangents.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-21 01:34 | [`10b9962`](https://github.com/amesyu/amesyu_cpplib/commit/10b9962e97ee4b7bcb947dafafa757f91df53515) | Preserve cassert in bundled geometry headers and add CC0 badge |
| 2026-12-20 19:07 | [`f2e7c53`](https://github.com/amesyu/amesyu_cpplib/commit/f2e7c5311b308c640f36b653d0ae2e3fcb6755e8) | Add polar angle sort, triangle point counts, minimum enclosing circle and common tangents |

</details>

## 凸包 (反時計回り, O(n log n))

`src/geometry/ConvexHull.hpp`

<details><summary>commit 履歴 (4)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-20 19:07 | [`f2e7c53`](https://github.com/amesyu/amesyu_cpplib/commit/f2e7c5311b308c640f36b653d0ae2e3fcb6755e8) | Add polar angle sort, triangle point counts, minimum enclosing circle and common tangents |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 三角形内の点の個数 (前計算 O(n(n+m) log(m+2)), クエリ O(1))

`src/geometry/CountPointsInTriangles.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-20 19:07 | [`f2e7c53`](https://github.com/amesyu/amesyu_cpplib/commit/f2e7c5311b308c640f36b653d0ae2e3fcb6755e8) | Add polar angle sort, triangle point counts, minimum enclosing circle and common tangents |

</details>

## 平面幾何一式

`src/geometry/Geometry2D.hpp`

<details><summary>commit 履歴 (4)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-20 19:07 | [`f2e7c53`](https://github.com/amesyu/amesyu_cpplib/commit/f2e7c5311b308c640f36b653d0ae2e3fcb6755e8) | Add polar angle sort, triangle point counts, minimum enclosing circle and common tangents |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 3 次元の点・ベクトル・平面

`src/geometry/Geometry3D.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 直線・線分・円周の交差判定と交点

`src/geometry/Intersection.hpp`

<details><summary>commit 履歴 (4)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:59 | [`ec19782`](https://github.com/amesyu/amesyu_cpplib/commit/ec197821bf4106b07173d1eeb0edc52bdd0d9785) | Filter circle intersections by distance along the segment |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 直線・射影・反射

`src/geometry/Line.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 最小包含円 (乱択逐次構築法, 期待 O(n))

`src/geometry/MinimumEnclosingCircle.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-21 01:34 | [`10b9962`](https://github.com/amesyu/amesyu_cpplib/commit/10b9962e97ee4b7bcb947dafafa757f91df53515) | Preserve cassert in bundled geometry headers and add CC0 badge |
| 2026-12-20 19:07 | [`f2e7c53`](https://github.com/amesyu/amesyu_cpplib/commit/f2e7c5311b308c640f36b653d0ae2e3fcb6755e8) | Add polar angle sort, triangle point counts, minimum enclosing circle and common tangents |

</details>

## 2 次元の点・ベクトル

`src/geometry/Point.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 多角形 (符号付き面積・内外判定・凸性)

`src/geometry/Polygon.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 回転キャリパー法 (凸多角形の直径, O(n))

`src/geometry/RotatingCalipers.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 線分・点との距離

`src/geometry/Segment.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Graph Template

`src/graph/GraphTemplate.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Strongly Connected Components (Kosaraju)

`src/graph/SCC.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 2-SAT

`src/graph/TwoSAT.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 対話問題のローカル実行と判定 (judge / solve)

`src/interactive/InteractiveJudge.hpp`

<details><summary>commit 履歴 (6)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-19 01:43 | [`8066aa0`](https://github.com/amesyu/amesyu_cpplib/commit/8066aa0b39a676ec3a2c33c174f44addf23765d7) | Run interactive judges and solvers over streams with stdin secrets and printable verdicts |
| 2026-12-19 00:11 | [`e43ff2f`](https://github.com/amesyu/amesyu_cpplib/commit/e43ff2fd6282e91b1f8c1cd720a13c3c749b8212) | Connect interactive judge and solver through streams, add Rollback Mo, port Doubling to monoid types |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 17:43 | [`26fa13f`](https://github.com/amesyu/amesyu_cpplib/commit/26fa13fad26f504cc01efef0c37ccfaebbd25bb1) | Allow argument-less interactive I/O and any integer type in RandomGenerator::uniform |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Baby-step Giant-step (a^x ≡ b mod m の最小の非負解, なければ -1)

`src/math/BabyStepGiantStep.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Binomial Coefficient (二項係数, 素数 mod)

`src/math/Binom.hpp`

<details><summary>commit 履歴 (4)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 23:45 | [`278a296`](https://github.com/amesyu/amesyu_cpplib/commit/278a296c36f91dc82f12abf7c1f2525005b25840) | Overload rep with ranges and steps, compact the template, and accept 2^31-1 in Binom |
| 2026-12-18 22:59 | [`8ca04ee`](https://github.com/amesyu/amesyu_cpplib/commit/8ca04ee6613cc53f4d0658ed653656c033c3e41e) | Document and assert the supported 31-bit prime range in Binom |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Chinese Remainder Theorem (中国剰余定理)

`src/math/ChineseRemainderTheorem.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-17 16:43 | [`9af20d1`](https://github.com/amesyu/amesyu_cpplib/commit/9af20d166d8f07b32e61071407675798c381533e) | Keep cassert when oj-bundle expands math headers on GCC 16 |
| 2026-12-17 16:42 | [`dd13de9`](https://github.com/amesyu/amesyu_cpplib/commit/dd13de9c83cb63ba57cf0cf21b444f572592bcf3) | Adopt CC0, credit third-party sources, fix math overflows and gate Pages on verification |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Sieve of Eratosthenes (最小素因数テーブル)

`src/math/Eratosthenes.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## オイラーの φ 関数

`src/math/EulerPhi.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Floor Sum

`src/math/FloorSum.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Math (mod, pow, extended gcd)

`src/math/Math.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-17 16:43 | [`9af20d1`](https://github.com/amesyu/amesyu_cpplib/commit/9af20d166d8f07b32e61071407675798c381533e) | Keep cassert when oj-bundle expands math headers on GCC 16 |
| 2026-12-17 16:42 | [`dd13de9`](https://github.com/amesyu/amesyu_cpplib/commit/dd13de9c83cb63ba57cf0cf21b444f572592bcf3) | Adopt CC0, credit third-party sources, fix math overflows and gate Pages on verification |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 行列 (加算・乗算とそれぞれの単位元を指定できる半環)

`src/math/Matrix.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## ModInt (コンパイル時 mod)

`src/math/ModInt.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 素数計数関数 π(n) (商ごとの篩, 空間 O(√n))

`src/math/PrimeCount.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Primitive Root (原始根)

`src/math/PrimitiveRoot.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Stern-Brocot Tree (正の既約分数, 経路は L / R のランレングス圧縮)

`src/math/SternBrocotTree.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## XOR 基底 (非負整数)

`src/math/XorBasis.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Gcd (区間の最大公約数)

`src/monoid/Gcd.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) | Add reusable monoids for range sums, extrema, gcd, xor and lazy updates |

</details>

## Max (区間最大値)

`src/monoid/Max.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) | Add reusable monoids for range sums, extrema, gcd, xor and lazy updates |

</details>

## Min (区間最小値)

`src/monoid/Min.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) | Add reusable monoids for range sums, extrema, gcd, xor and lazy updates |

</details>

## MinCount (区間加算・最小値とその重みの総和)

`src/monoid/MinCount.hpp`

<details><summary>commit 履歴 (4)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-19 00:11 | [`e43ff2f`](https://github.com/amesyu/amesyu_cpplib/commit/e43ff2fd6282e91b1f8c1cd720a13c3c749b8212) | Connect interactive judge and solver through streams, add Rollback Mo, port Doubling to monoid types |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## モノイドと遅延伝播の作用の型制約

`src/monoid/Monoid.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |

</details>

## 区間 chmin・chmax・加算・代入と区間最小値・最大値

`src/monoid/RangeMinMax.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) | Add reusable monoids for range sums, extrema, gcd, xor and lazy updates |

</details>

## 区間加算・代入・アフィン変換と区間和

`src/monoid/RangeSum.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) | Add reusable monoids for range sums, extrema, gcd, xor and lazy updates |

</details>

## Sum (区間和)

`src/monoid/Sum.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) | Add reusable monoids for range sums, extrema, gcd, xor and lazy updates |

</details>

## Xor (区間 XOR)

`src/monoid/Xor.hpp`

<details><summary>commit 履歴 (1)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:52 | [`36d8419`](https://github.com/amesyu/amesyu_cpplib/commit/36d84191151f9176c14f6e06f23c4a6227d541e2) | Add reusable monoids for range sums, extrema, gcd, xor and lazy updates |

</details>

## 単純グラフ生成 (無向, 木, DAG, 二部, 平面)

`src/random/GraphGenerator.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Xorshift64 (シード指定可, 乱数区間は [l,r))

`src/random/RandomGenerator.hpp`

<details><summary>commit 履歴 (4)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 17:43 | [`26fa13f`](https://github.com/amesyu/amesyu_cpplib/commit/26fa13fad26f504cc01efef0c37ccfaebbd25bb1) | Allow argument-less interactive I/O and any integer type in RandomGenerator::uniform |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 木の生成 (辺リスト, 頂点ラベルはランダム)

`src/random/TreeGenerator.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Binary Trie (多重集合, 一括 XOR, 順位, XOR 最小値・最大値)

`src/segment-tree/BinaryTrie.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Disjoint Sparse Table

`src/segment-tree/DisjointSparseTable.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Dynamic Segment Tree (AVL 木, 一点更新・区間積 O(log N), 空間 O(N))

`src/segment-tree/DynamicSegmentTree.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) | Add online DynamicFenwickTree and IntervalSet, accelerate segment trees and tree distance counting |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |

</details>

## Lazy Segment Tree

`src/segment-tree/LazySegmentTree.hpp`

<details><summary>commit 履歴 (4)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) | Add online DynamicFenwickTree and IntervalSet, accelerate segment trees and tree distance counting |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 永続配列 (set は新しい版を返す, get / set は O(log n))

`src/segment-tree/PersistentArray.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 永続遅延セグメント木 (set / apply は新しい版を返す)

`src/segment-tree/PersistentLazySegmentTree.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 永続セグメント木 (一点更新・区間積, set は新しい版を返す)

`src/segment-tree/PersistentSegmentTree.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Segment Tree

`src/segment-tree/SegmentTree.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) | Add online DynamicFenwickTree and IntervalSet, accelerate segment trees and tree distance counting |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Sqrt Tree (静的区間積, 構築 O(n log log n), クエリ O(1))

`src/segment-tree/SqrtTree.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Aho-Corasick (複数パターンの出現回数)

`src/string/AhoCorasick.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Eertree (回文木, 節点 0 と 1 は長さ -1 と 0 の根)

`src/string/Eertree.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Manacher (中心 i/2 の最長回文の長さ, 2n-1 要素)

`src/string/Manacher.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Rolling Hash (2 基数)

`src/string/RollingHash.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Run Length Encoding

`src/string/RunLengthEncoding.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Suffix Array (SA-IS) / LCP Array

`src/string/SuffixArray.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Trie (重複可, 文字列・接頭辞の個数)

`src/string/Trie.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## ワイルドカード付き文字列照合 (両側の ? に対応, O(n log n))

`src/string/WildcardPatternMatching.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Z Algorithm (各接尾辞と全体の最長共通接頭辞長)

`src/string/ZAlgorithm.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## ダブリング (k 回の遷移先と遷移に付随するモノイド積)

`src/technique/Doubling.hpp`

<details><summary>commit 履歴 (4)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-19 00:11 | [`e43ff2f`](https://github.com/amesyu/amesyu_cpplib/commit/e43ff2fd6282e91b1f8c1cd720a13c3c749b8212) | Connect interactive judge and solver through streams, add Rollback Mo, port Doubling to monoid types |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 包除原理 (f(mask) は選んだ集合の共通部分の大きさ)

`src/technique/InclusionExclusion.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## スライド最小値 (比較関数を指定可, O(n))

`src/technique/SlidingWindow.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 尺取り法 (各 l で条件を満たす最長の [l,r) の右端)

`src/technique/TwoPointers.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Contest Template

`src/template/Template.hpp`

<details><summary>commit 履歴 (5)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-19 00:49 | [`56c82dc`](https://github.com/amesyu/amesyu_cpplib/commit/56c82dc607e5e84c48ed6fce75371f6627801155) | Capitalize Convolution998244353 and Template header names and update references |
| 2026-12-18 23:45 | [`278a296`](https://github.com/amesyu/amesyu_cpplib/commit/278a296c36f91dc82f12abf7c1f2525005b25840) | Overload rep with ranges and steps, compact the template, and accept 2^31-1 in Binom |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:29 | [`36f6fdd`](https://github.com/amesyu/amesyu_cpplib/commit/36f6fdd81aaa4ec0b63a8f66992001f3063e2246) | Keep GCC target and optimization settings compatible with oj-bundle |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 補助木 (指定頂点と LCA からなる仮想木, 構築 O(k log k))

`src/tree/AuxiliaryTree.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Cartesian Tree (最小値が根)

`src/tree/CartesianTree.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Euler Tour (部分木を半開区間 [in[v],out[v]) に変換)

`src/tree/EulerTour.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 木の距離頻度表 (最長パス分解と畳み込み, O(n log n))

`src/tree/FrequencyTableOfTreeDistance.hpp`

<details><summary>commit 履歴 (4)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 23:15 | [`f713eb2`](https://github.com/amesyu/amesyu_cpplib/commit/f713eb223c03a21f952b95bb4f828d3cc4489a92) | Add online DynamicFenwickTree and IntervalSet, accelerate segment trees and tree distance counting |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Heavy Light Decomposition (重軽分解)

`src/tree/HeavyLightDecomposition.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Lowest Common Ancestor (Euler Tour + Disjoint Sparse Table)

`src/tree/LowestCommonAncestor.hpp`

<details><summary>commit 履歴 (2)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## パス上のモノイド積 (HLD + セグメント木, 非可換対応, O(log² n))

`src/tree/PathMonoidProduct.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 木の頂点和 (Euler Tour + Fenwick Tree, 更新・パス和 O(log n))

`src/tree/PathSum.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## Static Top Tree (木 DP の一点変更・全体再計算 O(log n))

`src/tree/StaticTopTree.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:56 | [`7dfb513`](https://github.com/amesyu/amesyu_cpplib/commit/7dfb5131835e392c4dc6089fa19cfbcdb7c07c16) | Keep cassert in oj-bundle output on GCC 16 and check generated Pages sources |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>

## 部分木の頂点積 (Euler Tour 順, 一点更新・部分木積 O(log n))

`src/tree/SubtreeProduct.hpp`

<details><summary>commit 履歴 (3)</summary>

| 日時 | commit | message |
| --- | --- | --- |
| 2026-12-18 22:43 | [`3fdcf2c`](https://github.com/amesyu/amesyu_cpplib/commit/3fdcf2c50ffd94cb1771ec6a53e4b28b35feaa7c) | Accept constrained monoid types in segment trees and range products |
| 2026-12-17 16:11 | [`b06e13f`](https://github.com/amesyu/amesyu_cpplib/commit/b06e13f7440c9873a9e0c9749b2b9c354f3a0aee) | Implement competitive programming library headers and add verification tests |
| 2026-12-17 15:07 | [`a446912`](https://github.com/amesyu/amesyu_cpplib/commit/a446912ca7e2c7b2ed835f1f2c74352b8d69da61) | Port library from amesyu_library |

</details>
