#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 1-based indexing used (allocated N + 5).
  - Path compression + Union by size gives nearly O(1) amortized time per operation: O(alpha(N)).
  - sz[find(u)] stores the size of the connected component containing u.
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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    DSU dsu(n);

    while (q--) {
        int type, u, v;
        cin >> type >> u >> v;

        if (type == 1) {
            dsu.merge(u, v);
        } else {
            cout << (dsu.con(u, v) ? "YES\n" : "NO\n");
        }
    }

    return 0;
}