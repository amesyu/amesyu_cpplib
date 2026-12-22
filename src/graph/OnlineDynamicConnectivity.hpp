#pragma once
#include <cassert>
#include <bits/stdc++.h>
#include "../data-structure/HashMap.hpp"

/**
 * @brief OnlineDynamicConnectivity
 * @link https://github.com/amesyu/amesyu_cpplib/blob/main/src/graph/OnlineDynamicConnectivity.hpp
 * @date 2026-12-22 22:51 (JST)
 * @commit ed64c9c
 */
class OnlineDynamicConnectivity {
    using Key = std::uint64_t;
    static constexpr int Tree = 1, Extra = 2;

    // レベル i の森はレベル i 以上の木辺を含む。各木の頂点数は N / 2^i 以下。
    // Euler Tour Tree では頂点は 1 回、木辺は往復 2 回現れる。添字 0 は空の部分木。
    struct Node {
        int ch[2] = {}, p = 0, size = 0;
        // 頂点では非木辺リストの先頭、木辺では最高レベルの往路のみ ~id、他は -1。
        int mark = 0, mask = 0;
        // 頂点は上下の同じ頂点、木辺の往路は down で下のレベルの往路を指す。
        int up = 0, down = 0;
        long long value = 0, sum = 0;
    };
    struct Edge {
        // v は現在のレベルの頂点番号。top は木辺の最高レベルの往路、非木辺なら 0。
        int v[2], top, count;
        int prev[2], next[2];
    };
    int n, groups;
    std::vector<Node> t;
    std::vector<Edge> edges{1};
    HashMap<Key, int> ids;
    int free_arc = 0, free_edge = 0;

    void check(int v) const { assert(0 <= v && v < n); }
    static Key key(int u, int v) {
        if (u > v) std::swap(u, v);
        return (Key(u) << 32) | unsigned(v);
    }
    static int flag(int mark) {
        return mark > 0 ? Extra : (mark < -1 ? Tree : 0);
    }
    void pull(int x) {
        Node& a = t[x];
        const Node &l = t[a.ch[0]], &r = t[a.ch[1]];
        a.size = l.size + r.size + (a.mark >= 0);
        a.mask = l.mask | r.mask | flag(a.mark);
        a.sum = l.sum + r.sum + a.value;
    }

    void rotate(int x) {
        int y = t[x].p, z = t[y].p;
        int d = t[y].ch[1] == x, b = t[x].ch[d ^ 1];
        if (z) t[z].ch[t[z].ch[1] == y] = x;
        t[x].p = z;
        t[x].ch[d ^ 1] = y;
        t[y].p = x;
        t[y].ch[d] = b;
        if (b) t[b].p = y;
        // 回転前の y の部分木がそのまま x の部分木になる。
        t[x].size = t[y].size;
        t[x].mask = t[y].mask;
        t[x].sum = t[y].sum;
        pull(y);
    }
    void splay(int x, int stop = 0) {
        while (t[x].p != stop) {
            int y = t[x].p, z = t[y].p;
            if (z != stop) rotate((t[z].ch[1] == y) == (t[y].ch[1] == x) ? y : x);
            rotate(x);
        }
    }
    // 短い探索なら回転を省く。深い場合は splay して償却計算量を保つ。
    int root(int v) {
        int x = v;
        for (int i = 0; i < 48; ++i) {
            if (!t[x].p) return x;
            x = t[x].p;
        }
        splay(v);
        return v;
    }
    bool connected(int u, int v) {
        if (u == v) return true;
        int a = root(u), b = root(v);
        // root(v) で根が変わるときも、同じ木なら元の根 a に親が付く。
        return a == b || t[a].p;
    }
    int join(int a, int b) {
        if (!a || !b) return a ? a : b;
        while (t[a].ch[1]) a = t[a].ch[1];
        splay(a);
        t[a].ch[1] = b;
        t[b].p = a;
        pull(a);
        return a;
    }
    int split_after(int x) {
        int b = t[x].ch[1];
        if (b) {
            t[b].p = 0;
            t[x].ch[1] = 0;
            pull(x);
        }
        return b;
    }

    // u, v は別々の木の根。A u B と C v D を A u (u,v) D C v (v,u) B にする。
    int link_roots(int u, int v, int mark) {
        int b = split_after(u);
        int mid = join(split_after(v), v);
        int x = free_arc;
        if (x) {
            free_arc = t[x].up;
            t[x] = t[x + 1] = Node{};
        } else {
            x = int(t.size());
            t.resize(x + 2);
        }
        t[x].mark = mark;
        t[x].ch[0] = u;
        t[x].ch[1] = mid;
        t[u].p = t[mid].p = x;
        t[x].p = x + 1;
        pull(x);
        t[x + 1].mark = -1;
        t[x + 1].ch[0] = x;
        t[x + 1].ch[1] = b;
        if (b) t[b].p = x + 1;
        pull(x + 1);
        return x;
    }

    // 2 回の出現を根とその子に集め、間の列と外側の列に分ける。
    int cut_arcs(int x) {
        int y = x + 1;
        splay(x);
        splay(y, x);
        int d = t[x].ch[1] == y;
        int a = t[x].ch[d ^ 1], b = t[y].ch[d ^ 1], c = t[y].ch[d];
        t[a].p = t[b].p = t[c].p = 0;
        int r = d ? join(a, c) : join(c, a);
        t[x].up = free_arc;
        free_arc = x;
        // 両方の木にこのレベルの非木辺がある場合だけ探索が必要。
        if (!(t[b].mask & t[r].mask & Extra)) return 0;
        return t[b].size < t[r].size ? b : r;
    }

    // 各頂点の非木辺は半辺番号 2*id + 端点番号 の双方向リストで管理する。
    int& prev(int h) { return edges[h >> 1].prev[h & 1]; }
    int& next(int h) { return edges[h >> 1].next[h & 1]; }
    void head(int v, int h) {
        if (bool(t[v].mark) == bool(h)) {
            t[v].mark = h;
        } else {
            splay(v);
            t[v].mark = h;
            pull(v);
        }
    }
    void attach(int id) {
        for (int i = 0; i < 2; ++i) {
            int v = edges[id].v[i], h = 2 * id + i, old = t[v].mark;
            prev(h) = 0;
            next(h) = old;
            if (old) prev(old) = h;
            head(v, h);
        }
    }
    void detach(int id) {
        for (int i = 0; i < 2; ++i) {
            int h = 2 * id + i, a = prev(h), b = next(h);
            if (a) next(a) = b;
            else head(edges[id].v[i], b);
            if (b) prev(b) = a;
        }
    }

    int marked(int x, int bit) {
        while (flag(t[x].mark) != bit) {
            int l = t[x].ch[0];
            x = (t[l].mask & bit) ? l : t[x].ch[1];
        }
        splay(x);
        return x;
    }

    // 上のレベルの頂点は初めて必要になったときだけ確保する。
    int higher(int v) {
        if (!t[v].up) {
            int x = int(t.size());
            t.emplace_back();
            t[x].size = 1;
            t[x].down = v;
            t[v].up = x;
        }
        return t[v].up;
    }
    void promote_tree(int x) {
        int id = ~t[x].mark;
        t[x].mark = -1;
        pull(x);
        Edge& e = edges[id];
        for (int& v : e.v) v = higher(v);
        splay(e.v[0]);
        splay(e.v[1]);
        int arc = link_roots(e.v[0], e.v[1], ~id);
        t[arc].down = x;
        e.top = arc;
    }

    // 代替辺を現在のレベルからレベル 0 までの森に加える。
    void reconnect(int id) {
        Edge& e = edges[id];
        int u = e.v[0], v = e.v[1], above = 0;
        while (u) {
            splay(u);
            splay(v);
            int x = link_roots(u, v, above ? -1 : ~id);
            if (above) t[above].down = x;
            else e.top = x;
            above = x;
            u = t[u].down;
            v = t[v].down;
        }
    }

    bool replace(int r) {
        // 少数の内部辺は一時退避し、すぐ代替辺が見つかれば木全体の昇格を省く。
        constexpr int batch = 16;
        int pending[batch], count = 0;
        bool found = false;
        while (t[r].mask & Extra) {
            int a = marked(r, Extra);
            int h = t[a].mark, id = h >> 1;
            int b = edges[id].v[(h & 1) ^ 1];
            splay(b);
            bool crosses = !t[a].p;
            detach(id);
            if (crosses) {
                reconnect(id);
                found = true;
                break;
            }
            pending[count++] = id;
            splay(a);
            r = a;
            if (count < batch && (t[r].mask & Extra)) continue;
            // 小さい側の木辺を昇格してから、その中に閉じている非木辺を昇格する。
            while (t[r].mask & Tree) {
                r = marked(r, Tree);
                promote_tree(r);
            }
            while (count) {
                int j = pending[--count];
                for (int& w : edges[j].v) w = t[w].up;
                attach(j);
            }
        }
        while (count) attach(pending[--count]);
        return found;
    }

  public:
    explicit OnlineDynamicConnectivity(int n) : n(n), groups(n) {
        assert(n >= 0);
        t.reserve(3 * n + 1);
        t.resize(n + 1);
        for (int i = 1; i <= n; ++i) t[i].size = 1;
    }
    explicit OnlineDynamicConnectivity(const std::vector<long long>& a)
        : OnlineDynamicConnectivity(int(a.size())) {
        for (int i = 1; i <= n; ++i) t[i].sum = t[i].value = a[i - 1];
    }

    bool link(int u, int v) {
        check(u);
        check(v);
        if (u == v) return false;
        auto [it, inserted] = ids.try_emplace(key(u, v), 0);
        if (!inserted) {
            ++edges[it->second].count;
            return false;
        }
        int id = free_edge;
        if (id) free_edge = edges[id].top;
        else {
            id = int(edges.size());
            edges.emplace_back();
        }
        it->second = id;
        edges[id] = {{u + 1, v + 1}, 0, 1, {}, {}};
        if (connected(u + 1, v + 1)) {
            attach(id);
            return false;
        }
        splay(u + 1);
        splay(v + 1);
        edges[id].top = link_roots(u + 1, v + 1, ~id);
        --groups;
        return true;
    }

    bool cut(int u, int v) {
        check(u);
        check(v);
        Key edge_key = key(u, v);
        int id = ids.get(edge_key);
        if (!id || --edges[id].count) return false;
        ids.erase(edge_key);
        Edge& e = edges[id];
        bool split = false;
        if (!e.top) {
            detach(id);
        } else {
            // 昇格するたびに成分サイズの上限が半減する。上のレベルから順に試す。
            int roots[std::numeric_limits<unsigned>::digits], k = 0;
            for (int x = e.top; x; x = t[x].down) {
                int r = cut_arcs(x);
                if (r) roots[k++] = r;
            }
            split = true;
            for (int i = 0; i < k; ++i) {
                if (replace(roots[i])) {
                    split = false;
                    break;
                }
            }
            groups += split;
        }
        e.top = free_edge;
        free_edge = id;
        return split;
    }

    bool same(int u, int v) {
        check(u);
        check(v);
        return connected(u + 1, v + 1);
    }
    int components() const { return groups; }
    int size(int v) {
        check(v);
        return t[root(v + 1)].size;
    }
    void add(int v, long long delta) {
        check(v);
        splay(v + 1);
        t[v + 1].value += delta;
        t[v + 1].sum += delta;
    }
    long long component_sum(int v) {
        check(v);
        return t[root(v + 1)].sum;
    }
};
