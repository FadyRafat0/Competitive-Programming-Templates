#include <bits/stdc++.h>
using namespace std;

/*
  Kosaraju's Algorithm (Strongly Connected Components & Condensation DAG)
  ----------------------------------------------------------------------
  * INDEXING:
      - All vertices: 1-BASED [1 ... n].
      - Forward edges:  adj[u].push_back(v)
      - Reverse edges:  rev[v].push_back(u)
      - Component ID:   id[u] (representative leader of u's SCC)
      - Condensation:   scc[id[u]] (directed DAG between component leaders)
  * COMPLEXITY: O(V + E log V) time, O(V + E) memory.
*/

const int N = 5e5 + 5;

vector<int> adj[N], rev[N], comp, order;
int id[N], n, m;
set<int> scc[N];

// 1->Based
// Resets graph and component data for multiple test cases
void init(int n) {
    comp.clear();
    order.clear();
    for (int i = 1; i <= n; ++i) {
        adj[i].clear();
        rev[i].clear();
        scc[i].clear();
        id[i] = 0;
    }
}

// 1->Based
// DFS traversal helper for forward/reverse passes
void dfs(int u, vector<int> g[], vector<bool>& vis) {
    vis[u] = true;
    for (auto& v : g[u]) {
        if (vis[v])
            continue;
        dfs(v, g, vis);
    }
    comp.push_back(u);
}

// 1->Based
// Identifies all SCCs and populates id[] and scc[] DAG
void build() {
    vector<bool> vis(n + 1, false);

    for (int i = 1; i <= n; ++i) {
        if (!vis[i])
            dfs(i, adj, vis);
    }

    order = comp;
    reverse(order.begin(), order.end());
    fill(vis.begin(), vis.end(), false);

    for (auto& i : order) {
        if (!vis[i]) {
            comp.clear();
            dfs(i, rev, vis);
            int leader = comp.front();
            for (auto& u : comp)
                id[u] = leader;
        }
    }

    for (int u = 1; u <= n; ++u) {
        for (auto& v : adj[u]) {
            if (id[u] != id[v]) {
                scc[id[u]].insert(id[v]);
            }
        }
    }
}