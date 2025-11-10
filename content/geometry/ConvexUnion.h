/**
 * Author: maxplus
 * Date: 2024-09-09
 * Description: O(N), a b restored, requires a b in minrot
 * Status: Submitted on WF21K
 */
#pragma once

vector<pt> unite(auto&& a, auto&& b) {
  if (a[0] < b[0]) return unite(b, a);
  pt z = b[0];
  vector<pt> res{z};
  a.push_back(a[0]);
  auto l = a.begin(), r = a.end(), j = b.begin();
  while (l < r - 1 && (r[-1] - z ^ r[-2] - z) > 0) --r;
  while (l < r - 1 && (l[0] - z ^ l[1] - z) < 0) ++l;
  r -= l < r - 1 && l[0] == r[-1];
  while (l < r || j < b.end()) {
    pt p = j == b.end() || l < r && (*l - z ^ *j - z
        ?: *j - *l & *j - z) > 0? *l++: *j++;
    while (res.size() > 1 && (p - res.back()
        ^ p - res.end()[-2]) >= 0) res.pop_back();
    res.push_back(p);
  }
  return a.pop_back(), res;
}
