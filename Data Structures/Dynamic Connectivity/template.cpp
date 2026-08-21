#include <bits/stdc++.h>
using namespace std;

/*
  Offline Dynamic Connectivity (Segment Tree over Time + Rollback DSU)
  --------------------------------------------------------------------
  - Maintains connected components offline under edge additions and deletions.
  - Complexity:
      * Segment Tree Depth: O(log Q)
      * DSU Operations: O(log N)
      * Overall Time: O(Q log Q log N)
      * Memory: O(Q log Q)
  - Crucial: Use DSU with Rollback (NO path compression).
*/

int const N = 3e5 + 5;

struct DSU {
    vector<int> par, sz;
    int comp;
    stack<array<int, 4>> st;

    void init(int n) {
        par = sz = vector<int>(n + 5);
        for (int i = 1; i <= n; ++i)
            par[i] = i, sz[i] = 1;
        comp = n;
    }

    int find(int u) {
        return (u == par[u] ? u : find(par[u]));
    }

    void merge(int u, int v) {
        u = find(u), v = find(v);
        st.push({-1, -1, -1, -1});
        if (u == v)
            return;
        if (sz[u] < sz[v])
            swap(u, v);
        --comp;
        st.pop();
        st.push({v, par[v], u, sz[u]});
        par[v] = u, sz[u] += sz[v];
    }

    void rollBack() {
        auto x = st.top();
        st.pop();
        if (x[0] == -1)
            return;
        ++comp;
        par[x[0]] = x[1];
        sz[x[2]] = x[3];
    }
} dsu;

vector<pair<int, int>> seg[N * 4];
int ans[N];

// Adds edge val = {u, v} to time range [st, en]
void update(int node, int l, int r, int st, int en, pair<int, int> val) {
    if (l > en || r < st)
        return;
    if (l >= st && r <= en) {
        seg[node].push_back(val);
        return;
    }
    int md = (l + r) / 2;
    update(node * 2, l, md, st, en, val);
    update(node * 2 + 1, md + 1, r, st, en, val);
}

// Traverses timeline, applies DSU merges, and answers queries at leaves
void build(int node, int l, int r) {
    for (auto& [a, b] : seg[node])
        dsu.merge(a, b);

    if (l == r) {
        ans[l] = dsu.comp;
        for (auto& [a, b] : seg[node])
            dsu.rollBack();
        return;
    }

    int md = (l + r) / 2;
    build(node * 2, l, md);
    build(node * 2 + 1, md + 1, r);

    for (auto& [a, b] : seg[node])
        dsu.rollBack();
}