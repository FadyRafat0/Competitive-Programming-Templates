#include <bits/stdc++.h>
using namespace std;

/*
  INDEXING CONVENTIONS:
  ---------------------
  - Vertices: 1-BASED (1 to N).
  - Array sz[], heavy[], adj[], ans[]: 1-BASED.
  - Parent of root: 0.

  COMPLEXITY:
  -----------
  - Time Complexity: O(N log N) total operations.
  - Space Complexity: O(N) auxiliary space.
*/

const int N = 2e5 + 5;

int n;
int col[N], sz[N], heavy[N], ans[N];
int freq[N], distinct_colors = 0;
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
// Computes subtree sizes and identifies the heavy child for each node
// Call: preDfs(root, 0)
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
// d = +1: Adds node u's contribution to global state
// d = -1: Removes node u's contribution from global state
void update(int u, int d) {
    if (d == 1) {
        if (++freq[col[u]] == 1)
            distinct_colors++;
    } else {
        if (--freq[col[u]] == 0)
            distinct_colors--;
    }
}

// 1->Based
// Recursively traverses the entire subtree of u to add/remove contributions
void collect(int u, int p, int d) {
    update(u, d);
    for (auto& v : adj[u]) {
        if (v == p)
            continue;
        collect(v, u, d);
    }
}

// 1->Based
// DSU on Tree / Sack algorithm
// keep = 1: Preserve this subtree's contributions for the parent
// keep = 0: Wipe this subtree's contributions after computing answer
// Call: dfs(root, 0, 0)
void dfs(int u, int p, bool keep) {
    // 1. Process light subtrees and wipe their results
    for (auto& v : adj[u]) {
        if (v == p || v == heavy[u])
            continue;
        dfs(v, u, false);
    }

    // 2. Process heavy subtree and KEEP its results
    if (heavy[u])
        dfs(heavy[u], u, true);

    // 3. Add current node u and light subtrees to the heavy child's state
    update(u, 1);
    for (auto& v : adj[u]) {
        if (v == p || v == heavy[u])
            continue;
        collect(v, u, +1);
    }

    // 4. Record answer for vertex u
    ans[u] = distinct_colors;

    // 5. If this node is a light child of its parent, wipe all contributions
    if (!keep)
        collect(u, p, -1);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n;

    init(n);

    for (int i = 1; i <= n; ++i) {
        cin >> col[i];
    }

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    preDfs(1, 0);
    dfs(1, 0, false);

    for (int i = 1; i <= n; ++i) {
        cout << ans[i] << (i == n ? "" : " ");
    }
    cout << "\n";

    return 0;
}