/**
 * Author: maxplus
 * Date: 2024-09-09
 * Description: O(N), a b restored
 * Status: Submitted on WF21K
 */
#pragma once

vector<pt> minkowski(auto&& a, auto&& b) {
  vector<pt> res;
  a.insert(a.end(), 2, a[0]);
  b.insert(b.end(), 2, b[0]);
  int i = 0, j = 0;
  while (i < a.size() - 2 || j < b.size() - 2) {
    res.push_back(a[i] + b[j]);
    auto cp = a[i + 1] - a[i] ^ b[j + 1] - b[j];
    i += cp >= 0 && i < a.size() - 2;
    j += cp <= 0 && j < b.size() - 2;
  }
  return a.resize(a.size() - 2), b.resize(b.size() - 2), res;
}
