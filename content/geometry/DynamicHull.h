/**
 * Author: Maxim Inyutin
 * Date: 10.07.2025
 * Source: https://codeforces.com/blog/entry/112458
 * Description: Dynamic convex hull, that supports:
 * 1. Point addition,
 * 2. Check if point is inside hull,
 * 3. Maintains current edges of hull.
 * For example you could maintain the area of the hull
 * Time: amortized O(\log n) per query
 * Status: AC some tasks (Kz NEC and AtCoder)
 */

#pragma once

#include "Point.h"

template <class T>
struct dynamic_hull_t {
    struct envelope_t {
        std::set<T> ps;
        std::set<T>::iterator it;
        void rem_point() {
            if (it != ps.begin()) rem_edge(*it, *prev(it));
            if (next(it) != ps.end()) rem_edge(*next(it), *it);
            it = ps.erase(it);
            if (it != ps.end() && it != ps.begin()) add_edge(*it, *prev(it));
        }
        void add_point(const T &p) {
            if (it != ps.end() && it != ps.begin()) rem_edge(*it, *prev(it));
            it = ps.insert(p).first;
            if (it != ps.begin()) add_edge(*it, *prev(it));
            if (next(it) != ps.end()) add_edge(*next(it), *it);
        }
        void insert(const T &p) {
            if (is_under(p)) return;
            if (ps.size() < 2) {
                add_point(p);
                return;
            }
            if (it != ps.end())
                while (next(it) != ps.end()) {
                    T cur = *it, nxt = *next(it);
                    if (cur.cross(nxt, p) >= 0)
                        rem_point();
                    else
                        break;
                }
            if (it != ps.begin())
                while (prev(it) != ps.begin()) {
                    --it;
                    auto cur = *it, prv = *prev(it);
                    if (prv.cross(cur, p) >= 0)
                        rem_point();
                    else {
                        ++it;
                        break;
                    }
                }
            add_point(p);
        }
        int is_under(const T &p) {
            it = ps.lower_bound(p);
            if (it == ps.end()) return 0;
            if (it == ps.begin()) return p == *it ? 2 : 0;
            T cur = *it, prv = *prev(it);
            auto cr = prv.cross(cur, p);
            return cr < 0 ? 1 : (cr == 0 ? 2 : 0);
        }
        ll area = 0;  // Example
        void add_edge(const T &a, const T &b) { area += a.cross(b); }
        void rem_edge(const T &a, const T &b) { area -= a.cross(b); }
    };
    ll get() { return upper.area + lower.area; }  // Example
    envelope_t upper, lower;
    void insert(const T &p) {
        upper.insert(p);
        lower.insert(p.perp().perp());
    }
    // 0 - false, 1 - under, 2 - on border
    int is_inside(const T &p) {
        int ru = upper.is_under(p), rd = lower.is_under(p.perp().perp());
        return ru == 2 || rd == 2 ? 2 : ru && rd;
    }
};
