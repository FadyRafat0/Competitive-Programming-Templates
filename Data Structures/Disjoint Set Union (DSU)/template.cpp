#include <bits/stdc++.h>
using namespace std;

/*
  Disjoint Set Union (DSU / Union-Find)
  -------------------------------------
  - Optimizations: Path Compression + Union by Size.
  - Complexity: O(alpha(N)) per operation (essentially O(1)).
  - Indexing: 1-based indexing by default.
*/

struct DSU {
    vector<int> par, sz;

    DSU(int n) {
        par = sz = vector<int>(n + 5);
        for (int i = 1; i <= n; ++i)
            par[i] = i, sz[i] = 1;
    }

    int find(int u) {
        return (u == par[u] ? u : par[u] = find(par[u]));
    }

    void merge(int u, int v) {
        u = find(u), v = find(v);
        if (u == v)
            return;
        if (sz[u] < sz[v])
            swap(u, v);
        par[v] = u, sz[u] += sz[v];
    }

    bool con(int u, int v) {
        return (find(u) == find(v));
    }
};