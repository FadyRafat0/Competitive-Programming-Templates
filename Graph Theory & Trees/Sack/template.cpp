#include <bits/stdc++.h>
using namespace std;

/*
  DSU on Tree / Sack (Small-to-Large on Trees)
  -------------------------------------------
  * INDEXING:
      - All nodes: 1-BASED [1 ... N].
      - Root node: 1 (parent of root = 0).
  * COMPLEXITY: O(N log N) time, O(N) memory.
  * EXECUTION:
      1. preDfs(1, 0);
      2. dfs(1, 0, false);
*/

const int N = 2e5 + 5;
int sz[N], heavy[N];
vector<int> adj[N];

// 1->Based
// Resets graph and tree metadata for multiple test cases
void init(int n) {
    for (int i = 1; i <= n; ++i) {
        adj[i].clear();
        heavy[i] = 0;
        sz[i] = 0;
    }
}

// 1->Based
// Calculates subtree sizes and finds the heavy child of each vertex
void preDfs(int u, int p) {
    sz[u] = 1;
    heavy[u] = 0;
    for (auto& v : adj[u]) {
        if (v == p)
            continue;
        preDfs(v, u);
        sz[u] += sz[v];
        if (sz[v] > sz[heavy[u]])
            heavy[u] = v;
    }
}

// 1->Based
// d = +1: Add vertex u's values to active state
// d = -1: Remove vertex u's values from active state
void update(int u, int d) {
    // TODO: Update your data structures (e.g. freq arrays, distinct counters)
}

// 1->Based
// Adds (d = +1) or removes (d = -1) the entire subtree of u
void collect(int u, int p, int d) {
    update(u, d);
    for (auto& v : adj[u]) {
        if (v == p)
            continue;
        collect(v, u, d);
    }
}

// 1->Based
// Sack traversal: solves subtree queries offline in O(N log N)
void dfs(int u, int p, bool keep) {
    for (auto& v : adj[u]) {
        if (v == p || v == heavy[u])
            continue;
        dfs(v, u, false);
    }

    if (heavy[u])
        dfs(heavy[u], u, true);

    update(u, 1);
    for (auto& v : adj[u]) {
        if (v == p || v == heavy[u])
            continue;
        collect(v, u, +1);
    }

    // TODO: Store answer for subtree u here (e.g. ans[u] = current_state)

    if (!keep)
        collect(u, p, -1);
}