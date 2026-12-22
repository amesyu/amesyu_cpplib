#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "../../src/graph/DifferenceConstraints.hpp"
#include "../../src/graph/BipartiteMatching.hpp"
using namespace std;

void test_constraints() {
    DifferenceConstraints<int> system(4);
    system.fix(0, 5);
    system.add_range(0, 1, -3, 4);
    system.add_lt(0, 1, 3);
    system.add_gt(0, 1, -3);
    system.add_range(2, 1, 10);
    system.add_lower_bound(2, 2);
    system.add_upper_bound(2, 9);
    auto result = system.solve();
    assert(result.feasible() && result.value(0) == 5 && result.value(result.origin()) == 0);
    assert(result.lower_bound(1) == 3 && result.upper_bound(1) == 7);
    assert(result.lower_bound(2) == 2 && result.upper_bound(2) == 9);
    assert(!result.lower_bound(3) && !result.upper_bound(3));
    assert(result.upper_bounds() == result.upper_bounds(result.origin()));
    system.add_eq(1, 2, 20);
    assert(!system.solve().feasible() && result.upper_bound(1) == 7);

    DifferenceConstraints large(2);
    large.add_le(0, 1, LLONG_MAX);
    assert(large.solve().max_difference(0, 1) == LLONG_MAX);
    large.add_le(0, 1, LLONG_MIN);
    assert(large.solve().max_difference(0, 1) == LLONG_MIN);
    large.add_le(1, 0, -1);
    assert(!large.solve().feasible());

    mt19937 random(71);
    constexpr long long inf = 1LL << 50;
    for (int trial = 0; trial < 500; ++trial) {
        int size = random() % 8, count = random() % 20;
        DifferenceConstraints constraints(size);
        vector dist(size + 1, vector<long long>(size + 1, inf));
        for (int vertex = 0; vertex <= size; ++vertex) dist[vertex][vertex] = 0;
        for (int index = 0; index < count; ++index) {
            int from = random() % (size + 1), to = random() % (size + 1);
            long long weight = int(random() % 12) - 4;
            constraints.add_le(from, to, weight);
            dist[from][to] = min(dist[from][to], weight);
        }
        for (int mid = 0; mid <= size; ++mid)
            for (int from = 0; from <= size; ++from)
                for (int to = 0; to <= size; ++to)
                    if (dist[from][mid] < inf && dist[mid][to] < inf)
                        dist[from][to] = min(dist[from][to], dist[from][mid] + dist[mid][to]);
        auto answer = constraints.solve();
        bool feasible = true;
        for (int vertex = 0; vertex <= size; ++vertex) feasible &= dist[vertex][vertex] == 0;
        assert(answer.feasible() == feasible);
        if (!feasible) {
            const auto& cycle = answer.negative_cycle();
            assert(!cycle.empty());
            int previous = cycle.back().to;
            long long total = 0;
            for (auto edge : cycle) {
                assert(previous == edge.from);
                previous = edge.to;
                total += edge.weight;
            }
            assert(total < 0);
            continue;
        }
        assert(int(answer.values().size()) == size);
        for (auto edge : constraints.constraints())
            assert(answer.value(edge.to) - answer.value(edge.from) <= edge.weight);
        for (int from = 0; from <= size; ++from) {
            auto bounds = answer.upper_bounds(from);
            for (int to = 0; to <= size; ++to) {
                auto upper = answer.max_difference(from, to);
                auto lower = answer.min_difference(to, from);
                if (to != size) assert(bounds[to] == upper);
                if (dist[from][to] == inf) assert(!upper && !lower);
                else assert(upper == dist[from][to] && lower == -dist[from][to]);
            }
        }
    }
}

void test_matching() {
    mt19937 random(64);
    for (int trial = 0; trial < 1000; ++trial) {
        int left = random() % 8, right = random() % 8;
        BipartiteMatching graph(left, right);
        vector<int> neighbors(left);
        for (int from = 0; from < left; ++from) {
            for (int to = 0; to < right; ++to) {
                int copies = random() % 3;
                if (copies) neighbors[from] |= 1 << to;
                while (copies--) graph.add_edge(from, to);
            }
        }
        int best = left;
        for (int mask = 0; mask < (1 << left); ++mask) {
            int required = 0;
            for (int from = 0; from < left; ++from)
                if (!(mask >> from & 1)) required |= neighbors[from];
            best = min(best, popcount(unsigned(mask)) + popcount(unsigned(required)));
        }
        auto pairs = graph.solve();
        assert(int(pairs.size()) == best);
        vector<bool> used_left(left), used_right(right);
        for (auto [from, to] : pairs) {
            assert(neighbors[from] >> to & 1);
            assert(!used_left[from] && !used_right[to]);
            used_left[from] = used_right[to] = true;
        }
    }
    constexpr int size = 100000;
    BipartiteMatching chain(size, size);
    for (int index = 1; index < size; ++index) {
        chain.add_edge(index - 1, index);
        chain.add_edge(index - 1, index - 1);
    }
    assert(chain.solve().size() == size - 1);
    chain.add_edge(size - 1, size - 1);
    assert(chain.solve().size() == size);
}

int main() {
    test_constraints();
    test_matching();
    long long left, right;
    cin >> left >> right;
    cout << left + right << '\n';
}
