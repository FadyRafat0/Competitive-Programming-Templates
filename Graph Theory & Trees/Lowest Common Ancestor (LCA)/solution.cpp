#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 1-based indexing used (vertices 1 to N).
  - Power of Two Lift: M = 20 is sufficient for N <= 2e5 (2^19 > 5e5).
  - Initialization: Call build(root, root) so jumping past the root safely stays at the root.
  - kth(u, k): Returns the k-th ancestor of u in O(log N).
  - lca(u, v): Finds the lowest common ancestor in O(log N).
  - Distance: dist(u, v) = lvl[u] + lvl[v] - 2 * lvl[lca(u, v)].
*/

int const N = 2e5 + 5, M = 20;
int par[N][M], lvl[N];
vector<int> adj[N];

void build(int u, int p) {
    par[u][0] = p;
    for (int i = 1; i < M; ++i)
        par[u][i] = par[par[u][i - 1]][i - 1];

    for (auto& v : adj[u]) {
        if (v == p)
            continue;
        lvl[v] = lvl[u] + 1;
        build(v, u);
    }
}

int kth(int u, int k) {
    for (int i = M - 1; i >= 0; --i)
        if (k & (1 << i))
            u = par[u][i];
    return u;
}

int lca(int u, int v) {
    if (lvl[u] < lvl[v])
        swap(u, v);
    u = kth(u, lvl[u] - lvl[v]);
    if (u == v)
        return u;
    for (int i = M - 1; i >= 0; --i)
        if (par[u][i] != par[v][i])
            u = par[u][i], v = par[v][i];
    return par[u][0];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    // Rooted at vertex 1
    build(1, 1);

    while (q--) {
        int u, v;
        cin >> u >> v;
        cout << lca(u, v) << "\n";
    }

    return 0;
}