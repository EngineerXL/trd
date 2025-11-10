/**
 * Author: bicsi
 * Source: https://codeforces.com/blog/entry/75885
 * Description: Stores undirected forest, can add/remove edges, reroot, ask lca/connectivity.
 * \textbf{1-based indexation.}
 * Stores path as aggregate for sum of node's weights on path, and virtual subtrees with same weight.
 * \textbf{Make sure your aggregate is ok with path reversals}
 * Time: All operations take amortized O(\log N).
 * Status: Tested on some spoj + cf problems
 */
#pragma once

struct SplayTree {
    struct Node {
        int ch[2] = {0, 0}, p = 0;
        ll self = 0, path = 0;        // Path aggregates
        ll sub = 0, vir = 0;          // Subtree aggregates
        bool flip = 0;                // Lazy tags
    };
    vector<Node> T;
    SplayTree(int n) : T(n + 1) {}
    void push(int v) {
        if (!v || !T[v].flip) return;
        int l = T[v].ch[0], r = T[v].ch[1];
        T[l].flip ^= 1, T[r].flip ^= 1;
        swap(T[v].ch[0], T[v].ch[1]);
        T[v].flip = 0;
    }
    void pull(int v) {
        int l = T[v].ch[0], r = T[v].ch[1];
        push(l), push(r);
        T[v].path = T[l].path + T[v].self + T[r].path;
        T[v].sub = T[v].vir + T[l].sub + T[r].sub + T[v].self;
    }
    void set(int v, int d, int y) {
        T[v].ch[d] = y, T[y].p = v, pull(v);
    }
    void splay(int v) {
        auto dir = [&](int v) {
            int p = T[v].p;
            if (!p) return -1;
            return T[p].ch[0] == v ? 0 : T[p].ch[1] == v ? 1 : -1;
        };
        auto rotate = [&](int v) {
            int y = T[v].p, z = T[y].p, dx = dir(v), dy = dir(y);
            set(y, dx, T[v].ch[!dx]), set(v, !dx, y);
            if (~dy) set(z, dy, v);
            T[v].p = z;
        };
        for (push(v); ~dir(v);) {
            int y = T[v].p, z = T[y].p;
            push(z), push(y), push(v);
            int dx = dir(v), dy = dir(y);
            if (~dy) rotate(dx != dy ? v : y);
            rotate(v);
        }
    }
};

struct LinkCut : SplayTree {
    LinkCut(int n) : SplayTree(n) {}
    int access(int x) {
        int u = x, v = 0;
        for (; u; v = u, u = T[u].p) {
            splay(u);
            int &ov = T[u].ch[1];
            push(ov);
            T[u].vir += T[ov].sub;
            T[u].vir -= T[v].sub;
            ov = v, pull(u);
        }
        return splay(x), v;
    }
    void reroot(int x) {
        access(x);
        T[x].flip ^= 1;
        push(x);
    }
    void link(int u, int v) {
        reroot(u), access(v);
        T[v].vir += T[u].sub;
        T[u].p = v;
        pull(v);
    }
    void cut(int u, int v) {
        reroot(u), access(v);
        T[v].ch[0] = T[u].p = 0;
        pull(v);
    }
    int lca(int u, int v) { // returns 0 if not connected
        if (u == v) return u;
        access(u);
        int ret = access(v);
        return T[u].p ? ret : 0;
    }
    bool same(int u, int v) {
        return lca(u,v);
    }
    ll subtree(int u, int v) {
        reroot(v), access(u);
        return T[u].vir + T[u].self;
    }
    ll path(int u, int v) {
        reroot(u), access(v);
        return T[v].path;
    }
    void update(int u, ll v) { // set value
        access(u), T[u].self = v, pull(u);
    }
};