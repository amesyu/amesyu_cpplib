#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "EulerTour.hpp"

/**
 * @brief LowestCommonAncestor
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/tree/LowestCommonAncestor.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 * @note 構築 O(N log N), クエリ O(1)
 */
struct LowestCommonAncestor {
public:
	LowestCommonAncestor(const Tree& tree, int root = 0) : n(tree.size()) {
		EulerTour tour(tree, root);
		parent = std::move(tour.parent);
		depth = std::move(tour.depth);
		order = std::move(tour.order);
		in = std::move(tour.in);
		table.emplace_back(n - 1);
		for (int index = 1; index < n; ++index)
			table[0][index - 1] = in[parent[order[index]]];
		for (int vertex = 0; vertex < n; ++vertex)
			in[vertex] = 2LL * in[vertex] - depth[vertex];
		for (int half = 1; half <= (n - 1) / 2; half *= 2) {
			auto& row = table.emplace_back(n - 2 * half);
			const auto& prev = table[table.size() - 2];
			for (int index = 0; index < int(row.size()); ++index)
				row[index] = std::min(prev[index], prev[index + half]);
		}
	}
	int get(int u, int v) const {
		assert(0 <= u && u < n && 0 <= v && v < n);
		if (u == v) return u;
		int left = preorder(u), right = preorder(v);
		if (left > right) std::swap(left, right);
		int level = std::bit_width(unsigned(right - left)) - 1;
		const auto& row = table[level];
		return order[std::min(row[left], row[right - (1 << level)])];
	}
	int dist(int u, int v) const {
		return depth[u] + depth[v] - 2 * depth[get(u, v)];
	}
	int n;
	std::vector<int> in, parent, depth;
private:
	std::vector<int> order;
	std::vector<std::vector<int>> table;
	int preorder(int vertex) const { return (unsigned(in[vertex]) + depth[vertex]) / 2; }
};
