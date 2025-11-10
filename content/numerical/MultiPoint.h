/**
 * Author: idc
 * Description: Computes polynomial of degree $n$ in $m$ points modulo prime. 
 * Time: O((n + m)\log(n)^{2})
 * Status: Tested on yosupo judge + PTZ23W Korotkevich contest problem E
 */
#pragma once

#include "NumberTheoreticTransform.h"

vl inverse(vl &f, int m) {
    int c = 1;
    while (c < m) c *= 2;
    m = c;
    vl a0(1, modpow(f[0], mod - 2));
    ll inv = (mod + 1) / 2;
    for (int d = 2; d <= m; d *= 2, inv = inv * (mod + 1) / 2 % mod) {
        vl f0(d);
        rep(i, 0, d) {
            if (i >= f.size()) break;
            f0[i] = f[i];
        }
        a0.resize(d);
        vl a2 = a0;
        ntt(a2), ntt(f0);
        rep(t, 0, 2) {
            rep(i, 0, d) f0[i] = f0[i] * a2[i] % mod * inv % mod;
            reverse(f0.begin() + 1, f0.end());
            ntt(f0);
            if (!t) {
                rep(i, 0, d / 2) f0[i] = 0;
                ntt(f0);
            }
        }
        rep(i, d / 2, d) {
            a0[i] = (a0[i] + mod - f0[i]);
            if (a0[i] >= mod) a0[i] -= mod;
        }
    }
    return a0;
}

array<vl, 2> polynomial_division(vl f, vl g) {
    vl rf = f, rg = g;
    ll n = f.size(), m = g.size();
    if (n < m) return {vl(1, 0), f};
    reverse(rf.begin(), rf.end());
    reverse(rg.begin(), rg.end());
    rg.resize(n - m + 1);
    rg = inverse(rg, n - m + 1);
    rg.resize(n - m + 1);
    rf.resize(n - m + 1);
    auto p = conv(rf, rg);
    p.resize(n - m + 1);
    reverse(p.begin(), p.end());
    auto q = conv(p, g);
    rep(i, 0, q.size()) q[i] = (f[i] + mod - q[i]) % mod;
    while (q.size() > 1 && !q.back())q.pop_back();
    return {p, q};
}

vl multipoint(vl &f, vl ps) {
    int m = ps.size(), c = 1, bit = 0;
    while (c < m) {
        c *= 2;
        bit++;
    }
    if (c == 1) {
        vl g = {mod - ps[0], 1};
        return polynomial_division(f, g)[1];
    }
    ps.resize(c);
    vector<vector<vl>> ta(bit);
    rep(i, 0, bit) ta[i].resize(1 << (bit - i));
    rep(i, 0, c) ta[0][i] = {mod - ps[i], 1};
    rep(i, 1, bit)rep(j, 0, ta[i - 1].size() / 2)ta[i][j] = conv(ta[i - 1][2 * j], ta[i - 1][2 * j + 1]);
    vl res(c);
    vector<vl> cur = {f};
    rep(i, 0, bit) {
        vector<vl> nex(cur.size() * 2);
        rep(j, 0, cur.size()) {
            nex[2 * j] = polynomial_division(cur[j], ta[bit - 1 - i][2 * j])[1];
            nex[2 * j + 1] = polynomial_division(cur[j], ta[bit - 1 - i][2 * j + 1])[1];
        }
        cur.swap(nex);
    }
    rep(i, 0, cur.size()) {
        res[i] = polynomial_division(cur[i], ta[0][i])[1][0];
    }
    return {res.begin(), res.begin() + m};
}