#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 1-based indexing for graph vertices and time steps [1 ... Q].
  - Segment Tree over time: stores edge lifespans [l, r].
  - Rollback DSU: restores state without path compression in O(log N) per merge/find.
  - Complexity: O(Q log Q log N) total time and O(Q log Q) memory.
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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    map<pair<int, int>, int> last_seen;

    for (int t = 1; t <= q; ++t) {
        char type;
        int u, v;
        cin >> type >> u >> v;
        if (u > v)
            swap(u, v);

        if (type == '+') {
            last_seen[{u, v}] = t;
        } else {
            int st_time = last_seen[{u, v}];
            update(1, 1, q, st_time, t - 1, {u, v});
            last_seen.erase({u, v});
        }
    }

    // Edges still present at the end of time Q
    for (auto& [edge, st_time] : last_seen) {
        update(1, 1, q, st_time, q, edge);
    }

    dsu.init(n);
    build(1, 1, q);

    for (int t = 1; t <= q; ++t) {
        cout << ans[t] << "\n";
    }

    return 0;
}