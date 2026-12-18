#pragma once
#include <cassert>
#include <bits/stdc++.h>
// oj-bundle は #pragma GCC を扱えないため _Pragma で書く
_Pragma("GCC target(\"avx2\")")
_Pragma("GCC optimize(\"O3,unroll-loops\")")

/**
 * @brief Contest Template
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/template/Template.hpp
 * @date 2026-12-19 00:49 (JST)
 * @commit 56c82dc
 */
using namespace std;
using i32 = int; using i64 = long long; using f32 = float; using f64 = double; using f80 = long double;

// rep(i, n): [0, n), rep(i, l, r): [l, r), rep(i, l, r, d): d > 0 なら [l, r) を昇順, d < 0 なら (r, l] を降順 (d != 0). 端点は最初に 1 回だけ評価する.
#define overload4(a, b, c, d, e, ...) e
#define rep1(i, n) for (i64 i = 0, i##_end = (n); i < i##_end; ++i)
#define rep2(i, l, r) for (i64 i = (l), i##_end = (r); i < i##_end; ++i)
#define rep3(i, l, r, d) for (i64 i = (l), i##_end = (r), i##_step = (assert((d) != 0), (d)); i##_step > 0 ? i < i##_end : i > i##_end; i += i##_step)
#define rep(...) overload4(__VA_ARGS__, rep3, rep2, rep1)(__VA_ARGS__)
#define all(x) (x).begin(), (x).end()

template <class T, class U> ostream& operator<<(ostream& os, const pair<T, U>& p) { return os << "(" << p.first << ", " << p.second << ")"; }
template <class T> istream& operator>>(istream& is, vector<T>& v) { for (auto& x : v) is >> x; return is; }
template <class T> ostream& operator<<(ostream& os, const vector<T>& v) { for (int i = 0; i < (int)v.size(); i++) os << (i ? " " : "") << v[i]; return os; }

inline void YesNo(bool yn) { cout << (yn ? "Yes" : "No") << endl; }
inline void YesNoExit(bool yn) { YesNo(yn); exit(0); }

template <class T, class U> bool chmin(T& x, U y) { return y < x ? (x = y, true) : false; }
template <class T, class U> bool chmax(T& x, U y) { return x < y ? (x = y, true) : false; }

inline void out() { cout << '\n'; }
template <class T, class... Ts> void out(const T& a, const Ts&... b) { cout << a; ((cout << ' ' << b), ...); cout << '\n'; }

constexpr array<i32, 4> dx4 = {0, 1, 0, -1}, dy4 = {1, 0, -1, 0};
constexpr array<i32, 8> dx8 = {0, 1, 1, 1, 0, -1, -1, -1}, dy8 = {1, 1, 0, -1, -1, -1, 0, 1};
constexpr i64 MOD = 998244353;
constexpr i32 INF = 1e9 + 2525;
constexpr i64 LINF = 1e18 + 25252525;
