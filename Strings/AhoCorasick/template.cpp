#include <bits/stdc++.h>
using namespace std;

/*
  Aho-Corasick Automaton
  ---------------------
  - Alphabet: Default is lowercase English ('a' - 'z'). Adjust C and get() for other alphabets.
  - Construction: ALWAYS call compute() AFTER inserting all patterns and BEFORE querying.
  - Patterns: Pass unique 0-based index for each pattern in add_pattern.
  - Complexity:
      * Construction: O(Sum of |P_i| * C)
      * Matching: O(|S| + total matches)
*/

struct AC {
    int N;
    int const C = 26;
    vector<vector<int>> next, out;
    vector<int> link, out_link, cnt;

    AC() : N(0) {
        node(); // Initialize root node (0)
    }

    int node() {
        link.emplace_back(0);
        out_link.emplace_back(0);
        next.emplace_back(C, 0);
        out.emplace_back(0);
        cnt.emplace_back(0);
        return N++;
    }

    int get(char c) {
        return c - 'a';
    }

    // Inserts a pattern into the trie
    int add_pattern(const string &s, int idx) {
        int u = 0;
        for (auto &c : s) {
            if (next[u][get(c)] == 0) {
                next[u][get(c)] = node();
            }
            u = next[u][get(c)];
        }
        out[u].push_back(idx);
        cnt[u]++;
        return u;
    }

    // Builds failure transitions (link) and dictionary jumps (out_link) via BFS
    void compute() {
        queue<int> q;
        q.push(0);

        while (!q.empty()) {
            int u = q.front();
            q.pop();

            for (int c = 0; c < C; ++c) {
                int v = next[u][c];
                if (v == 0) {
                    next[u][c] = next[link[u]][c];
                } else {
                    link[v] = (u ? next[link[u]][c] : 0);
                    out_link[v] = (out[link[v]].size() ? link[v] : out_link[link[v]]);
                    q.push(v);
                }
            }
        }
    }

    // Returns all 0-based starting indices for each pattern in text s
    // O(|s| * sqrt(sum of patterns length))
    vector<vector<int>> get_ans(const string &s, const vector<string> &patterns) {
        int n = patterns.size();
        vector<vector<int>> ret(n);
        int u = 0;

        for (int i = 0; i < (int)s.size(); ++i) {
            u = next[u][get(s[i])];
            for (int v = u; v; v = out_link[v]) {
                for (auto &idx : out[v]) {
                    ret[idx].push_back(i - patterns[idx].size() + 1);
                }
            }
        }
        return ret;
    }

    // Returns total count of pattern occurrences in text s
    int get_occ(const string &s) {
        int u = 0, ret = 0;
        for (auto &c : s) {
            u = next[u][get(c)];
            for (int v = u; v; v = out_link[v]) {
                ret += cnt[v];
            }
        }
        return ret;
    }
};