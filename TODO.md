# TODO

`[x]` は実装済み, `[v]` は実装済みかつ verify 済み.

## Segment Tree (`src/segment-tree/`)
- [v]: SegmentTree, LazySegmentTree — `SegmentTree.hpp`, `LazySegmentTree.hpp`
- [v]: CompressedSegmentTree, CompressedLazySegmentTree — `CompressedSegmentTree.hpp`, `CompressedLazySegmentTree.hpp`
- [v]: SegmentTreeBeats — `SegmentTreeBeats.hpp`
- [x]: DynamicSegmentTree — `DynamicSegmentTree.hpp`
- [x]: PersistentArray, PersistentSegmentTree, PersistentLazySegmentTree — `PersistentArray.hpp`, `PersistentSegmentTree.hpp`, `PersistentLazySegmentTree.hpp`
- [v]: DynamicLazySegmentTree — `DynamicLazySegmentTree.hpp`
- [v]: DisjointSparseTable — `DisjointSparseTable.hpp`
- [x]: SqrtTree — `SqrtTree.hpp`
- [x]: BinaryTrie — `BinaryTrie.hpp`
- [x]: LiChaoTree — `LiChaoTree.hpp`

## Graph (`src/graph/`)
- [x]: OnlineDynamicConnectivity, OfflineDynamicConnectivity — `OnlineDynamicConnectivity.hpp`, `OfflineDynamicConnectivity.hpp`
- [v]: GraphTemplate — `GraphTemplate.hpp`
- [v]: SCC — `SCC.hpp`
- [v]: TwoSAT — `TwoSAT.hpp`
- [x]: DifferenceConstraints (牛ゲー) — `DifferenceConstraints.hpp`
- [x]: BipartiteMatching — `BipartiteMatching.hpp`
- [x]: PRandR — `PRandR.hpp`
- [x]: Doubling — `Doubling.hpp`

## Tree (`src/tree/`)
- [v]: LowestCommonAncestor — `LowestCommonAncestor.hpp`
- [x]: EulerTour — `EulerTour.hpp`
- [v]: HeavyLightDecomposition — `HeavyLightDecomposition.hpp`
- [v]: CartesianTree — `CartesianTree.hpp`
- [x]: AuxiliaryTree — `AuxiliaryTree.hpp`
- [x]: StaticTopTree — `StaticTopTree.hpp`

- [x]: PathSum — `PathSum.hpp`
- [x]: PathMonoidProduct — `PathMonoidProduct.hpp`
- [x]: SubtreeProduct — `SubtreeProduct.hpp`

## Fenwick Tree (BIT) (`src/fenwick-tree/`)
- [v]: CompressedFenwickTree — `CompressedFenwickTree.hpp` (ランダムテストのみ)
- [v]: DynamicFenwickTree — `DynamicFenwickTree.hpp`
- [v]: FenwickTree — `FenwickTree.hpp` (`FenwickTree`, `ExFenwickTree`)

## Math (`src/math/`)
- [v]: ModInt — `ModInt.hpp`
- [v]: Binom — `Binom.hpp`
- [x]: BinomArbitraryMod, BinomPrefixSum — `BinomArbitraryMod.hpp`, `BinomPrefixSum.hpp`
- [v]: FloorSum — `FloorSum.hpp`
- [v]: Eratosthenes — `Eratosthenes.hpp`
- [x]: SegmentedSieve — `SegmentedSieve.hpp`
- [v]: Math — `Math.hpp`
- [x]: EulerPhi — `EulerPhi.hpp`
- [x]: PrimeCount — `PrimeCount.hpp`
- [v]: PrimitiveRoot — `PrimitiveRoot.hpp` (ランダムテストのみ)
- [x]: XorBasis — `XorBasis.hpp`
- [v]: ChineseRemainderTheorem — `ChineseRemainderTheorem.hpp` (ランダムテストのみ)
- [x]: BabyStepGiantStep — `BabyStepGiantStep.hpp`
- [x]: Matrix — `Matrix.hpp`
- [x]: SternBrocotTree — `SternBrocotTree.hpp`

## String (`src/string/`)
- [v]: RollingHash — `RollingHash.hpp`
- [x]: RollingHashMonoid, RollingHashPrefix — `RollingHashMonoid.hpp`
- [x]: ZAlgorithm — `ZAlgorithm.hpp`
- [x]: PrefixFunction — `PrefixFunction.hpp`
- [x]: Manacher — `Manacher.hpp`
- [x]: SuffixArray — `SuffixArray.hpp`
- [x]: AhoCorasick — `AhoCorasick.hpp`
- [x]: Trie — `Trie.hpp`
- [x]: CharTransitions — `CharTransitions.hpp`
- [x]: WildcardPatternMatching — `WildcardPatternMatching.hpp`
- [x]: Eertree — `Eertree.hpp`
- [v]: RunLengthEncoding — `RunLengthEncoding.hpp` (ランダムテストのみ)

## Monoid, group (`src/monoid/`)
- [x]: Sum, Min, Max, Gcd, Xor — `Sum.hpp`, `Min.hpp`, `Max.hpp`, `Gcd.hpp`, `Xor.hpp`
- [x]: RangeSum — `RangeSum.hpp`
- [x]: RangeMinMax — `RangeMinMax.hpp`
- [x]: MinCount — `MinCount.hpp`

## Convolution & FPS (`src/convolution/`)
- [x]: ZetaMobiusTransform — `ZetaMobiusTransform.hpp`
- [x]: XorConvolution — `XorConvolution.hpp`
- [x]: Convolution — `Convolution.hpp`
- [v]: Convolution998244353 — `Convolution998244353.hpp`
- [x]: FormalPowerSeries — `FormalPowerSeries.hpp`
- [x]: SparseFPSPow — `SparseFPSPow.hpp`
- [x]: MinPlusConvolution — `MinPlusConvolution.hpp`
- [x]: AndConvolution — `AndConvolution.hpp`
- [x]: OrConvolution — `OrConvolution.hpp`

## Other Data Structures / Algorithms (`src/data-structure/`)
- [v]: HashMap (`HashMapInt`, `HashMapll`) — `HashMap.hpp`
- [x]: ConvexHullTrick — `ConvexHullTrick.hpp`
- [x]: IntervalSet — `IntervalSet.hpp`
- [v]: PrefixSumMultiset — `PrefixSumMultiset.hpp` (ランダムテストのみ. モノイド一般化は TODO)
- [v]: CompressHelper — `CompressHelper.hpp` (ランダムテストのみ)
- [x]: WaveletMatrix, BitVector — `WaveletMatrix.hpp`, `BitVector.hpp`
- [v]: CumulativeSum — `CumulativeSum.hpp`
- [x]: CumulativeSum2D — `CumulativeSum2D.hpp`
- [v]: UnionFind — `UnionFind.hpp`
- [x]: WeightedUnionFind — `WeightedUnionFind.hpp`
- [v]: ExtPriorityQueue — `ExtPriorityQueue.hpp` (ランダムテストのみ)

## Binary Search (`src/binary-search/`)
- [x]: BinarySearch — `BinarySearch.hpp`
- [x]: LowerUpperBound — `LowerUpperBound.hpp`
- [x]: TernarySearch — `TernarySearch.hpp`
- [x]: GoldenSectionSearch — `GoldenSectionSearch.hpp`

## Random Generator (`src/random/`)
- [x]: RandomGenerator — `RandomGenerator.hpp`
- [x]: TreeGenerator — `TreeGenerator.hpp`
- [x]: GraphGenerator — `GraphGenerator.hpp`

## Interactive (`src/interactive/`)
- [v]: InteractiveJudge — `InteractiveJudge.hpp`

## Flow (`src/flow/`)
- [x]: Dinic — `Dinic.hpp`
- [x]: FordFulkerson — `FordFulkerson.hpp`
- [x]: MinCostFlow — `MinCostFlow.hpp`

## Geometry (`src/geometry/`)
- [x]: Geometry2D, Geometry3D — `Geometry2D.hpp`, `Geometry3D.hpp`
- [v]: ArgSort — `ArgSort.hpp`
- [v]: CountPointsInTriangles — `CountPointsInTriangles.hpp`
- [x]: MinimumEnclosingCircle — `MinimumEnclosingCircle.hpp`
- [x]: CommonTangents — `CommonTangents.hpp`
- [x]: ConvexHull — `ConvexHull.hpp`
- [x]: RotatingCalipers — `RotatingCalipers.hpp`
- [x]: Polygon, Circle, Line, Segment, Point — `Polygon.hpp`, `Circle.hpp`, `Line.hpp`, `Segment.hpp`, `Point.hpp`
- [x]: Intersection — `Intersection.hpp`

## Typical Problems (`src/typical/`)
- [x]: AreaOfUnionOfRectangles — `AreaOfUnionOfRectangles.hpp`
- [v]: RectangleSum — `RectangleSum.hpp`
- [v]: StaticRectangleAddRectangleSum — `StaticRectangleAddRectangleSum.hpp`
- [x]: RangeMexQuery — `RangeMexQuery.hpp`
- [v]: SubsetSum — `SubsetSum.hpp` (ランダムテストのみ)
- [v]: FrequencyTableOfTreeDistance — `FrequencyTableOfTreeDistance.hpp`
- [x]: Inversion — `Inversion.hpp`
- [v]: LIS — `LIS.hpp`

## Techniques (`src/technique/`)
- [x]: TwoPointers — `TwoPointers.hpp`
- [x]: SlidingWindow — `SlidingWindow.hpp`
- [x]: InclusionExclusion — `InclusionExclusion.hpp`
- [x]: MoAlgorithm — `MoAlgorithm.hpp`
- [x]: RollbackMo — `RollbackMo.hpp`
- [x]: MonotoneMinima — `MonotoneMinima.hpp`
- [x]: MonotonicStack — `MonotonicStack.hpp`

## Template (`src/template/`)
- [v]: Template — `Template.hpp`
