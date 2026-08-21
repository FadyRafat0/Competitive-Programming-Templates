#include <bits/stdc++.h>
using namespace std;

/*
  INDEXING CONVENTIONS:
  ---------------------
  - Vertices: 1-BASED (1 to N).
  - adj[u]: Forward graph edges (1-based).
  - rev[u]: Transposed/reversed graph edges (1-based).
  - id[u]:  Component leader ID for vertex u (1-based).
  - scc[u]: Adjacency list of the Condensation DAG (using set to remove duplicate edges).

  COMPLEXITY:
  -----------
  - Time Complexity:  O(V + E log V) due to std::set for condensation edges (O(V + E) with
  vector/sorting).
  - Space Complexity: O(V + E) space.
*/

const int N = 5e5 + 5;

vector<int> adj[N], rev[N], comp, order;
int id[N], n, m;
set<int> scc[N];

// 1->Based
// Resets graph and SCC state for multiple test cases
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
// Standard DFS for topological ordering and component extraction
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
// Builds SCCs and condensation DAG in O(V + E log V)
void build() {
    vector<bool> vis(n + 1, false);

    // Step 1: Forward pass to get order sorted by exit times
    for (int i = 1; i <= n; ++i) {
        if (!vis[i])
            dfs(i, adj, vis);
    }

    order = comp;
    reverse(order.begin(), order.end());
    fill(vis.begin(), vis.end(), false);

    // Step 2: Reverse pass on transposed graph to extract SCCs
    for (auto& i : order) {
        if (!vis[i]) {
            comp.clear();
            dfs(i, rev, vis);
            int leader = comp.front();
            for (auto& u : comp)
                id[u] = leader;
        }
    }

    // Step 3: Build the condensation DAG
    for (int u = 1; u <= n; ++u) {
        for (auto& v : adj[u]) {
            if (id[u] != id[v]) {
                scc[id[u]].insert(id[v]);
            }
        }
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    if (!(cin >> n >> m))
        return 0;

    init(n);

    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        rev[v].push_back(u);
    }

    build();

    // Count unique SCCs
    set<int> unique_sccs;
    for (int i = 1; i <= n; ++i)
        unique_sccs.insert(id[i]);

    cout << unique_sccs.size() << "\n";

    for (int i = 1; i <= n; ++i)
        cout << id[i] << (i == n ? "" : " ");
    cout << "\n";

    // Count unique condensation DAG edges
    int dag_edges = 0;
    for (auto& leader : unique_sccs)
        dag_edges += scc[leader].size();

    cout << dag_edges << "\n";

    return 0;
}