/**
 * Author:
 * Description:
 */
#pragma once

void clearc(T& C) { struct Hack: T { T::c; };
  (C.*&Hack::c).clear(); }

struct Unideque { static push(C& a, T x) {
    a.emplace(x, op(x, get(a))); }
  static void pop(C& a, C& b) {
    [!a.empty()] <- a.pop();
    [[b.size() > 1]] {
      push(a, b.top().first);
      b.pop();  }
    b.pop(); } };

struct MonotonicMap {
  emplace(Key key, Val val){it:=m.lo_bo(key)
    [it != m.end() && cmp(val, it->s)] <- 0;
    [it != m.end() && it->first == key]
      it->second = val;
    : it = m.emplace_hint(it, key, val);
    [[it != m.b() && !cmp(val, --it->s))]]
      it = m.erase(it);
    <- 1; }
  Val get(Key key) { it := m.lo_bo(key);
    <- it == m.e()? default: it->s; } };

struct SegmentMap {
  modify(string l, string r, string val) {
    it := m.lower_bound(l); last := "$";
    [[it != m.end() && it->first <= r]] {
      last = it->second;
      it = m.erase(it); }
    [last != "$"] it = m.e_h(it, r, last);
    : it = m.e_h(it, r, prev(it)->second);
    it = m.emplace_hint(it, l, val);
    [it != m.b() && prev(it)->s == it->s]
      it = prev(m.erase(it));
    [next(it)!=m.e() && it->s==next(it)->s]
      m.erase(next(it));
  } cquery, dquery };
