#pragma once
#include <cassert>
#include <bits/stdc++.h>

/**
 * @brief Stern-Brocot Tree (正の既約分数, 経路は L / R のランレングス圧縮)
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/math/SternBrocotTree.hpp
 * @date 2026-12-18 22:56 (JST)
 * @commit 7dfb513
 */
struct SternBrocotTree {
    using Fraction = std::pair<long long, long long>;
    using Path = std::vector<std::pair<char, long long>>;

    static Path encode(long long a, long long b) {
        assert(a > 0 && b > 0);
        Path res;
        while (a != b) {
            if (a < b) {
                long long k = (b - 1) / a;
                res.emplace_back('L', k);
                b -= a * k;
            } else {
                long long k = (a - 1) / b;
                res.emplace_back('R', k);
                a -= b * k;
            }
        }
        return res;
    }

    static std::pair<Fraction, Fraction> range(const Path& path) {
        Fraction l{0, 1}, r{1, 0};
        for (auto [dir, k] : path) {
            assert((dir == 'L' || dir == 'R') && k >= 0);
            auto& x = dir == 'L' ? r : l;
            auto& y = dir == 'L' ? l : r;
            x.first += k * y.first;
            x.second += k * y.second;
        }
        return {l, r};
    }

    static Fraction decode(const Path& path) {
        auto [l, r] = range(path);
        return {l.first + r.first, l.second + r.second};
    }

    static Fraction lca(Fraction x, Fraction y) {
        auto a = encode(x.first, x.second), b = encode(y.first, y.second);
        Path c;
        for (int i = 0; i < int(std::min(a.size(), b.size())); ++i) {
            if (a[i].first != b[i].first) break;
            c.push_back(std::min(a[i], b[i]));
            if (a[i] != b[i]) break;
        }
        return decode(c);
    }

    static std::optional<Fraction> ancestor(Fraction x, long long depth) {
        assert(depth >= 0);
        Path path;
        for (auto [dir, k] : encode(x.first, x.second)) {
            if (!depth) break;
            path.emplace_back(dir, std::min(depth, k));
            depth -= path.back().second;
        }
        if (depth) return std::nullopt;
        return decode(path);
    }
};
