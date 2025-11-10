/**
 * Author: cki86201
 * Description: Builds dominator tree for directed graph with root $s$.
 * All nodes must be reachable from root. Use solve with root = $s$ and vector for tree-parent.
 * Time: O((E + V)log(V))
 * Status: Tested on  The 3rd Universal Cup. Stage 20: Kunming A:Antivirus
 */

#pragma once
 
struct dtree {
    vector<vector<int>> E, RE, rdom;

    vector<int> S, RS, par, val, sdom, rp, dom;

    int cs{};

    dtree(int n) {
        par = val = dom = sdom = rp = dom = S = RS = vector<int>(n + 1);
        E = RE = rdom = vector<vector<int>>(n + 1);
    }

    void add_edge(int x, int y) { E[x].push_back(y); }

    void unite(int x, int y) { par[x] = y; }

    int find(int x, int c = 0) {
        if (par[x] == x) return c ? -1 : x;
        int p = find(par[x], 1);
        if (p == -1) return c ? par[x] : val[x];
        if (sdom[val[x]] > sdom[val[par[x]]]) val[x] = val[par[x]];
        par[x] = p;
        return c ? p : val[x];
    }

    void dfs(int x) {
        RS[S[x] = ++cs] = x;
        par[cs] = sdom[cs] = val[cs] = cs;
        for (int e: E[x]) {
            if (S[e] == 0) dfs(e), rp[S[e]] = S[x];
            RE[S[e]].push_back(S[x]);
        }
    }

    int solve(int s, vector<int> &p) {
        dfs(s);
        for (int i = cs; i; i--) {
            for (int e: RE[i]) sdom[i] = min(sdom[i], sdom[find(e)]);
            if (i > 1) rdom[sdom[i]].push_back(i);
            for (int e: rdom[i]) {
                int p = find(e);
                if (sdom[p] == i) dom[e] = i;
                else dom[e] = p;
            }
            if (i > 1) unite(i, rp[i]);
        }
        for (int i = 2; i <= cs; i++) if (sdom[i] != dom[i]) dom[i] = dom[dom[i]];
        for (int i = 2; i <= cs; i++) p[RS[i]] = RS[dom[i]];
        return cs;
    }
};