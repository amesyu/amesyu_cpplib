# TODO

`[x]` は実装済み, `[v]` は実装済みかつ verify 済み.

## Segment Tree (`src/segment-tree/`)
- [v]: Segment Tree, Lazy Segment Tree — `SegmentTree.hpp`, `LazySegmentTree.hpp`
- [x]: Dynamic Segment Tree (AVL tree) — `DynamicSegmentTree.hpp`
- [x]: Persistent Array, Segment Tree, Lazy Segment Tree — `PersistentArray.hpp`, `PersistentSegmentTree.hpp`, `PersistentLazySegmentTree.hpp`
- [v]: Disjoint Sparse Table — `DisjointSparseTable.hpp`
- [x]: Sqrt Tree — `SqrtTree.hpp`
- [x]: Binary Trie (multiset, XOR all, min/max XOR, k-th, lower/upper bound) — `BinaryTrie.hpp`

## Graph (`src/graph/`)
- [v]: Graph Template — `GraphTemplate.hpp`
- [v]: SCC — `SCC.hpp`
- [v]: Two SAT — `TwoSAT.hpp`
- [x]: PRandR — `PRandR.hpp`

## Tree (`src/tree/`)
- [v]: Lowest Common Ancestor — `LowestCommonAncestor.hpp`
- [x]: Euler Tour — `EulerTour.hpp`
- [v]: Heavy Light Decomposition — `HeavyLightDecomposition.hpp`
- [v]: CartesianTree — `CartesianTree.hpp`
- [x]: Auxiliary Tree — `AuxiliaryTree.hpp`
- [x]: STT (static top tree) — `StaticTopTree.hpp`

- [x]: Path Sum (Euler Tour + Fenwick Tree or Cumulative Sum) — `PathSum.hpp`
- [x]: Path Monoid Product (HLD + Segment Tree) — `PathMonoidProduct.hpp`
- [x]: SubTree Product (Euler Tour + Segment Tree) — `SubtreeProduct.hpp`

- [v]: frequency-table-of-tree-distance (O(n log n)) — `FrequencyTableOfTreeDistance.hpp`

## Fenwick Tree (BIT) (`src/fenwick-tree/`)
- [v]: Dynamic Fenwick Tree (online, sum, max_right, min_left) — `DynamicFenwickTree.hpp`
- [v]: BIT, Range Update, Point Update — `FenwickTree.hpp` (`FenwickTree`, `ExFenwickTree`)

## Math (`src/math/`)
- [v]: Modint — `ModInt.hpp`
- [v]: Binom Coefficient — `Binom.hpp`
- [v]: Floor Sum — `FloorSum.hpp`
- [v]: Eratosthenes — `Eratosthenes.hpp`
- [v]: Math (Exgcd, pow) — `Math.hpp`
- [x]: Euler's Totient Function — `EulerPhi.hpp`
- [x]: prime count — `PrimeCount.hpp`
- [v]: primitive root — `PrimitiveRoot.hpp` (ランダムテストのみ)
- [x]: XOR Basis — `XorBasis.hpp`
- [v]: Chinese Remainder Theorem — `ChineseRemainderTheorem.hpp` (ランダムテストのみ)
- [x]: Baby-step Giant-step — `BabyStepGiantStep.hpp`
- [x]: Matrix (semiring) — `Matrix.hpp`
- [x]: Stern Brocot Tree — `SternBrocotTree.hpp`

## String (`src/string/`)
- [v]: Rolling Hash — `RollingHash.hpp`
- [x]: Z Algorithm — `ZAlgorithm.hpp`
- [x]: Manacher's Algorithm — `Manacher.hpp`
- [x]: Suffix Array — `SuffixArray.hpp`
- [x]: Aho Corasick — `AhoCorasick.hpp`
- [x]: Trie — `Trie.hpp`
- [x]: WildCard Pattern Matching — `WildcardPatternMatching.hpp`
- [x]: eerTree — `Eertree.hpp`
- [v]: Run Length Encoding — `RunLengthEncoding.hpp` (ランダムテストのみ)

## Monoid, group (`src/monoid/`)
- [x]: Sum, Min, Max, Gcd, Xor — `Sum.hpp`, `Min.hpp`, `Max.hpp`, `Gcd.hpp`, `Xor.hpp`
- [x]: Range Add / Set / Affine, Range Sum — `RangeSum.hpp`
- [x]: Range Chmin / Chmax / Clamp / Add / Set, Range Min and Max — `RangeMinMax.hpp`
- [x]: MinCount (range add, weighted minimum count) — `MinCount.hpp`

## Convolution & FPS (`src/convolution/`)
- [x]: zeta / Möbius transform — `ZetaMobiusTransform.hpp`
- [x]: xor convolution (Hadamard transform) — `XorConvolution.hpp`
- [x]: NTT — `Convolution.hpp`
- [v]: Convolution mod 998244353 (radix-4 NTT) — `Convolution998244353.hpp`
- [x]: FPS pow inv exp sqrt — `FormalPowerSeries.hpp`
- [x]: Sparse FPS pow — `SparseFPSPow.hpp`
- [x]: Min-plus convolution (convex / concave) — `MinPlusConvolution.hpp`
- [x]: AND convolution (superset) — `AndConvolution.hpp`
- [x]: OR convolution (subset) — `OrConvolution.hpp`

## Other Data Structures / Algorithms (`src/data-structure/`)
- [x]: AreaOfUnionOfRectangles (MinCount + lazy_segtree) — `AreaOfUnionOfRectangles.hpp`
- [x]: Convex Hull Trick (Deque, online) — `ConvexHullTrick.hpp`
- [x]: Interval Set (rank, k-th, prev, next) — `IntervalSet.hpp`
- [v]: Treap with prefix sum — `PrefixSumMultiset.hpp` (ランダムテストのみ. モノイド一般化は TODO)
- [x]: Monotonic Stack — `MonotonicStack.hpp`
- [x]: Monotone Minima — `MonotoneMinima.hpp`
- [x]: LiChaoTree — `LiChaoTree.hpp`
- [v]: Compresshelper — `CompressHelper.hpp` (ランダムテストのみ)
- [x]: Wavelet Matrix (bit vector) — `WaveletMatrix.hpp`, `BitVector.hpp`
- [x]: Range Mex Query — `RangeMexQuery.hpp`
- [v]: Cumulative Sum (1D) — `CumulativeSum.hpp`
- [x]: Cumulative Sum (2D) — `CumulativeSum2D.hpp`
- [x]: Mo's Algorithm — `MoAlgorithm.hpp`
- [x]: Rollback Mo — `RollbackMo.hpp`
- [v]: Union Find — `UnionFind.hpp`
- [x]: Weighted Union Find (group potentials) — `WeightedUnionFind.hpp`
- [v]: Erasable Priority Queue — `ExtPriorityQueue.hpp` (ランダムテストのみ)

## Binary Search (`src/binary-search/`)
- [x]: Binary Search max right of monotone function — `BinarySearch.hpp`
- [x]: Binary Search lower bound, upper bound — `LowerUpperBound.hpp`
- [x]: Ternary Search — `TernarySearch.hpp`
- [x]: golden-section-search — `GoldenSectionSearch.hpp`

## Random Generator (`src/random/`)
- [x]: Random Generator (xor shift) — `RandomGenerator.hpp`
- [x]: Tree Generator (random, caterpillar, star, complete, path) — `TreeGenerator.hpp`
- [x]: Graph Generator (random, tree, DAG, bipartite, planar) — `GraphGenerator.hpp`

## Interactive (`src/interactive/`)
- [v]: Interactive Judge (judge / solve, AC / WA / QLE / IDLE) — `InteractiveJudge.hpp`

## Flow (`src/flow/`)
- [x]: Dinic — `Dinic.hpp`
- [x]: Ford Fulkerson — `FordFulkerson.hpp`
- [x]: mcf graph — `MinCostFlow.hpp`

## Geometry (`src/geometry/`)
- [x]: Geometry (2D, 3D) — `Geometry2D.hpp`, `Geometry3D.hpp`
- [v]: Sort Points by Argument — `ArgSort.hpp`
- [v]: Count Points in Triangles — `CountPointsInTriangles.hpp`
- [x]: Minimum Enclosing Circle — `MinimumEnclosingCircle.hpp`
- [x]: Common Tangents of Two Circles — `CommonTangents.hpp`
- [x]: Convex Hull (Graham Scan, Monotone Chain) — `ConvexHull.hpp`
- [x]: Rotating Calipers — `RotatingCalipers.hpp`
- [x]: Polygon, Circle, Line, Segment, Point — `Polygon.hpp`, `Circle.hpp`, `Line.hpp`, `Segment.hpp`, `Point.hpp`
- [x]: Geometry Intersection (line-line, line-segment, segment-segment, circle-line, circle-segment, circle-circle) — `Intersection.hpp`

## Techniques (`src/technique/`)
- [x]: Two Pointers (add, rem, like Mo's algorithm + check(bool)) — `TwoPointers.hpp`
- [x]: Sliding Window (lambda function) — `SlidingWindow.hpp`
- [x]: inclusion/exclusion helper — `InclusionExclusion.hpp`
- [x]: monoid on doubling — `Doubling.hpp`

## Template (`src/template/`)
- [v]: Contest Template — `Template.hpp`
