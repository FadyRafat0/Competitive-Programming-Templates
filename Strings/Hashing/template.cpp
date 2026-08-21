#include <bits/stdc++.h>
using namespace std;

/*
  Heavy-Light Decomposition (HLD)
  -------------------------------
  - Vertex indexing: 1-based [1 ... N].
  - Segment Tree indexing: 0-based [0 ... N - 1] matching id[u].
  - Path Queries: O(log^2 N) combined with a Segment Tree.
  - Subtree of u: corresponds to contiguous interval [id[u], id[u] + sz[u] - 1].
*/

int const N = 2e5 + 10;
int sz[N], lvl[N], par[N], head[N], big[N], id[N], vals[N], n, timer = 0;
vector<int> adj[N];

void dfs(int u, int p) {
    sz[u] = 1;
    for (auto& v : adj[u]) {
        if (v == p)
            continue;
        lvl[v] = lvl[u] + 1;
        par[v] = u;
        dfs(v, u);
        sz[u] += sz[v];
        if (sz[v] > sz[big[u]])
            big[u] = v;
    }
}

void flat(int u, int p) {
    id[u] = timer++;
    if (big[u]) {
        head[big[u]] = head[u];
        flat(big[u], u);
    }
    for (auto& v : adj[u]) {
        if (v == p || v == big[u])
            continue;
        head[v] = v;
        flat(v, u);
    }
}

void init(int n) {
    for (int i = 1; i <= n; ++i)
        big[i] = 0;
    timer = 0;
    head[1] = 1;
    dfs(1, 1);
    flat(1, 1);
}

// Commutative path decomposition: returns list of [l, r] segments
vector<pair<int, int>> path(int u, int v) {
    vector<pair<int, int>> ret;
    while (true) {
        if (head[u] == head[v]) {
            if (lvl[u] > lvl[v])
                swap(u, v);
            // Vertex values: {id[u], id[v]}. Edge values: {id[u] + 1, id[v]}
            ret.emplace_back(id[u], id[v]);
            break;
        }
        if (lvl[head[u]] < lvl[head[v]])
            swap(u, v);
        ret.emplace_back(id[head[u]], id[u]);
        u = par[head[u]];
    }
    return ret;
}

// Non-commutative / Directional path decomposition (from u to v)
// a: segments traversed upwards from u to LCA (must be queried reversed)
// b: segments traversed downwards from LCA to v
void get_directional_path(int u, int v, vector<pair<int, int>>& a, vector<pair<int, int>>& b) {
    while (true) {
        if (head[u] == head[v]) {
            if (lvl[u] > lvl[v])
                a.emplace_back(id[v], id[u]);
            else
                b.emplace_back(id[u], id[v]);
            break;
        }
        if (lvl[head[u]] > lvl[head[v]]) {
            a.emplace_back(id[head[u]], id[u]);
            u = par[head[u]];
        } else {
            b.emplace_back(id[head[v]], id[v]);
            v = par[head[v]];
        }
    }
    reverse(b.begin(), b.end());
}