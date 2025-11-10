/**
 * Author: Unknown
 * Date: ????-??-??
 * Description: Linear algorithm for building suffix automaton.
 * Time: $O(N * Alpha)$
 * Status: not-stressed, used a lot
 */
#pragma once

struct SuffixAutomaton {
	vector<map<char, int>> edges;
	vector<int> link, length, is_terminated;
	int last{0};

	SuffixAutomaton() {
		length.push_back(0);
		link.push_back(-1);
		is_terminated.push_back(0);
		edges.emplace_back();
	}

	SuffixAutomaton(const string &s) : SuffixAutomaton() {
		for (auto c: s) add(c);
	}

	void add(char c) {
		edges.emplace_back();
		link.push_back(0);
		length.push_back(length[last] + 1);
		is_terminated.push_back(0);
		int v = edges.size() - 1;
		int p = last;
		while (~p && !edges[p].count(c)) {
			edges[p][c] = v;
			p = link[p];
		}
		if (~p) {
			int q = edges[p][c];
			if (length[q] == length[p] + 1) {
				link[v] = q;
			} else {
				edges.push_back(edges[q]);
				length.push_back(length[p] + 1);
				is_terminated.push_back(is_terminated[q]);
				link.push_back(link[q]);
				int clone = edges.size() - 1;
				link[q] = link[v] = clone;
				while (~p && edges[p].count(c) && edges[p][c] == q) {
					edges[p][c] = clone;
					p = link[p];
				}
			}
		}
		last = v;
	}

	void set_terminate() {
		int p = last;
		while (p) {
			is_terminated[p] = 1;
			p = link[p];
		}
	}
};
