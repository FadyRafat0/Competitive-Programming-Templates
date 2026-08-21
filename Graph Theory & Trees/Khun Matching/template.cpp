#include <bits/stdc++.h>
using namespace std;

/*
  Kuhn's Algorithm (Maximum Bipartite Matching)
  ---------------------------------------------
  - Indexing: 1-based indexing for both partitions (Left: 1..n, Right: 1..m).
  - Graph: Directed edges added from left node u to right node v via add_edge(u, v).
  - Time Complexity: O(V * E)
  - Space Complexity: O(V + E)
*/

struct Kuhn {
    vector<vector<int>> adj;
    vector<int> mt, used;
    int n, m, timer = 0;

    Kuhn(int n, int m) : n(n), m(m) {
        adj.resize(n + 5);
        used.resize(n + 5);
        mt.resize(m + 5, -1);
    }

    void add_edge(int u, int v) {
        adj[u].push_back(v);
    }

    bool try_kuhn(int u) {
        if (used[u] == timer)
            return false;
        used[u] = timer;
        for (auto& v : adj[u]) {
            if (mt[v] == -1 || try_kuhn(mt[v])) {
                mt[v] = u;
                return true;
            }
        }
        return false;
    }

    int max_matching() {
        int ret = 0;
        for (int i = 1; i <= n; i++)
            ++timer, ret += try_kuhn(i);
        return ret;
    }

    vector<pair<int, int>> getMatches() {
        vector<pair<int, int>> ret;
        for (int i = 1; i <= m; i++) {
            if (mt[i] != -1)
                ret.emplace_back(mt[i], i);
        }
        return ret;
    }
};