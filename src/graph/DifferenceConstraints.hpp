#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "GraphTemplate.hpp"

/**
 * @brief DifferenceConstraints
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/graph/DifferenceConstraints.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
template<class Cost = long long>
class DifferenceConstraints {
    static_assert(std::is_signed_v<Cost> && std::is_integral_v<Cost> && sizeof(Cost) <= 8);
    using Wide = __int128_t;
    static long long narrow(Wide value) {
        if (value < LLONG_MIN || value > LLONG_MAX)
            throw std::overflow_error("DifferenceConstraints: bound out of range");
        return static_cast<long long>(value);
    }

public:
    using value_type = long long;
    struct Constraint {
        int from, to;
        value_type weight;
    };

    class Result {
        friend class DifferenceConstraints;
        WeightedGraph<Wide> graph;
        std::vector<value_type> solution;
        std::vector<Constraint> cycle;

        explicit Result(int count) : graph(count + 1) {}
        std::vector<std::optional<Wide>> distances(int source) const {
            assert(feasible() && 0 <= source && source <= origin());
            using Entry = std::pair<Wide, int>;
            std::priority_queue<Entry, std::vector<Entry>, std::greater<>> heap;
            std::vector<std::optional<Wide>> dist(graph.size());
            dist[source] = 0;
            heap.emplace(0, source);
            while (!heap.empty()) {
                auto [cost, from] = heap.top();
                heap.pop();
                if (cost != *dist[from]) continue;
                for (auto [to, weight] : graph[from]) {
                    Wide next = cost + weight;
                    if (!dist[to] || next < *dist[to]) {
                        dist[to] = next;
                        heap.emplace(next, to);
                    }
                }
            }
            for (int vertex = 0; vertex < graph.size(); ++vertex)
                if (dist[vertex]) *dist[vertex] += Wide(value(vertex)) - value(source);
            return dist;
        }

    public:
        int size() const { return graph.size() - 1; }
        int origin() const { return size(); }
        bool feasible() const { return cycle.empty(); }
        const std::vector<Constraint>& negative_cycle() const { return cycle; }
        const std::vector<value_type>& values() const {
            assert(feasible());
            return solution;
        }
        value_type value(int vertex) const {
            assert(feasible() && 0 <= vertex && vertex <= origin());
            return vertex == origin() ? 0 : solution[vertex];
        }
        std::vector<std::optional<value_type>> upper_bounds(int source) const {
            auto dist = distances(source);
            std::vector<std::optional<value_type>> bounds(size());
            for (int vertex = 0; vertex < size(); ++vertex)
                if (dist[vertex]) bounds[vertex] = narrow(*dist[vertex]);
            return bounds;
        }
        auto upper_bounds() const { return upper_bounds(origin()); }
        std::optional<value_type> max_difference(int from, int to) const {
            assert(0 <= to && to <= origin());
            auto bound = distances(from)[to];
            if (!bound) return std::nullopt;
            return narrow(*bound);
        }
        std::optional<value_type> min_difference(int from, int to) const {
            assert(0 <= from && from <= origin());
            auto bound = distances(to)[from];
            if (!bound) return std::nullopt;
            return narrow(-*bound);
        }
        auto upper_bound(int vertex) const { return max_difference(origin(), vertex); }
        auto lower_bound(int vertex) const { return min_difference(origin(), vertex); }
    };

private:
    int count;
    std::vector<Constraint> edges;
    std::size_t add(int from, int to, value_type weight) {
        assert(0 <= from && from <= count && 0 <= to && to <= count);
        edges.push_back({from, to, weight});
        return edges.size() - 1;
    }

public:
    explicit DifferenceConstraints(int size = 0) : count(size) { assert(0 <= size && size < INT_MAX); }
    int size() const { return count; }
    int origin() const { return count; }
    std::size_t constraint_count() const { return edges.size(); }
    const std::vector<Constraint>& constraints() const { return edges; }
    void reserve(std::size_t capacity) { edges.reserve(capacity); }
    std::size_t add_le(int from, int to, Cost bound) { return add(from, to, bound); }
    std::size_t add_ge(int from, int to, Cost bound) { return add(to, from, narrow(-Wide(bound))); }
    std::size_t add_lt(int from, int to, Cost bound) { return add(from, to, narrow(Wide(bound) - 1)); }
    std::size_t add_gt(int from, int to, Cost bound) { return add(to, from, -1LL - bound); }
    std::pair<std::size_t, std::size_t> add_range(int from, int to, Cost lower, Cost upper) {
        return {add_ge(from, to, lower), add_le(from, to, upper)};
    }
    std::pair<std::size_t, std::size_t> add_eq(int from, int to, Cost diff) {
        auto reverse = narrow(-Wide(diff));
        return {add(from, to, diff), add(to, from, reverse)};
    }
    auto add_upper_bound(int vertex, Cost bound) { return add_le(origin(), vertex, bound); }
    auto add_lower_bound(int vertex, Cost bound) { return add_ge(origin(), vertex, bound); }
    auto fix(int vertex, Cost fixed) { return add_eq(origin(), vertex, fixed); }
    auto add_range(int vertex, Cost lower, Cost upper) { return add_range(origin(), vertex, lower, upper); }

    Result solve() const {
        Result result(count);
        std::vector<Wide> potential(count + 1);
        std::vector<std::size_t> parent(count + 1);
        for (int pass = 0; pass <= count; ++pass) {
            int last = -1;
            for (std::size_t index = 0; index < edges.size(); ++index) {
                auto [from, to, weight] = edges[index];
                if (potential[to] <= potential[from] + weight) continue;
                potential[to] = potential[from] + weight;
                parent[to] = index;
                last = to;
            }
            if (last == -1) break;
            if (pass == count) {
                for (int step = 0; step <= count; ++step) last = edges[parent[last]].from;
                int vertex = last;
                do {
                    const auto& edge = edges[parent[vertex]];
                    result.cycle.push_back(edge);
                    vertex = edge.from;
                } while (vertex != last);
                std::reverse(result.cycle.begin(), result.cycle.end());
                return result;
            }
        }
        result.solution.resize(count);
        for (int vertex = 0; vertex < count; ++vertex)
            result.solution[vertex] = narrow(potential[vertex] - potential[origin()]);
        for (auto [from, to, weight] : edges)
            result.graph.add_directed_edge(from, to, weight + potential[from] - potential[to]);
        return result;
    }
};
