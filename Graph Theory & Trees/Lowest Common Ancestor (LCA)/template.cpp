#include <bits/stdc++.h>
using namespace std;

/*
  Binary Lifting (Lowest Common Ancestor & K-th Ancestor)
  -------------------------------------------------------
  - Time Complexity:
      * Preprocessing: O(N log N) via build(root, root)
      * LCA Query:     O(log N)
      * K-th Ancestor: O(log N)
  - Space Complexity: O(N log N)
  - Formula for Tree Distance: lvl[u] + lvl[v] - 2 * lvl[lca(u, v)]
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

int dist(int u, int v) {
    return lvl[u] + lvl[v] - 2 * lvl[lca(u, v)];
}