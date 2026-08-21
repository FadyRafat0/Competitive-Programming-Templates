#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 1-based indexing for tree vertices (1 to N).
  - Flattened IDs: id[u] is in range [0, N - 1], suitable for 0-indexed Segment Tree.
  - ALWAYS call init(n) AFTER building adj[].
  - Edge weights: Change range in path() to {id[u] + 1, id[v]} when head[u] == head[v].
*/

int const N = 2e5 + 10;
int sz[N], lvl[N], par[N], head[N], big[N], id[N], vals[N], n, timer = 0;
vector<int> adj[N];

// Segment Tree for Point Update and Range Max Query over HLD IDs [0 ... N - 1]
struct SegTree {
    vector<long long> tree;
    int size;

    void init(int n) {
        size = n;
        tree.assign(4 * n, -1e18);
    }

    void update(int node, int l, int r, int idx, long long val) {
        if (l == r) {
            tree[node] = val;
            return;
        }
        int md = (l + r) / 2;
        if (idx <= md)
            update(node * 2, l, md, idx, val);
        else
            update(node * 2 + 1, md + 1, r, idx, val);
        tree[node] = max(tree[node * 2], tree[node * 2 + 1]);
    }

    long long query(int node, int l, int r, int ql, int qr) {
        if (l > qr || r < ql)
            return -1e18;
        if (l >= ql && r <= qr)
            return tree[node];
        int md = (l + r) / 2;
        return max(query(node * 2, l, md, ql, qr), query(node * 2 + 1, md + 1, r, ql, qr));
    }
} seg;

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

// Decomposes path between u and v into O(log N) contiguous intervals in SegTree
vector<pair<int, int>> path(int u, int v) {
    vector<pair<int, int>> ret;
    while (true) {
        if (head[u] == head[v]) {
            if (lvl[u] > lvl[v])
                swap(u, v);
            // Vertex values: {id[u], id[v]}. For Edge values: {id[u] + 1, id[v]}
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

long long query_path(int u, int v) {
    long long ans = -1e18;
    for (auto& [l, r] : path(u, v)) {
        ans = max(ans, seg.query(1, 0, n - 1, l, r));
    }
    return ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    cin >> n >> q;

    for (int i = 1; i <= n; ++i) {
        cin >> vals[i];
    }

    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    init(n);
    seg.init(n);

    for (int i = 1; i <= n; ++i) {
        seg.update(1, 0, n - 1, id[i], vals[i]);
    }

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int u;
            long long x;
            cin >> u >> x;
            seg.update(1, 0, n - 1, id[u], x);
        } else {
            int u, v;
            cin >> u >> v;
            cout << query_path(u, v) << "\n";
        }
    }

    return 0;
}