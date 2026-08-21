#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 1-based indexing for tree vertices (1 to N).
  - Centroid decomposition guarantees maximum recursion depth of O(log N).
  - Frequency Array: cnt[d] tracks nodes at distance d from the current centroid.
  - Resetting: Always clean up cnt[] using dfs_add with delta = -1 instead of memset to maintain
  O(comp_size).
  - Multiple test cases: Reset removed[] and clear adj[].
*/

int const N = 1e5 + 5;
int n, k, removed[N], sz[N];
vector<int> adj[N];
int cnt[N];
long long total_paths = 0;

int get_sz(int u, int p) {
    sz[u] = 1;
    for (auto& v : adj[u]) {
        if (v == p || removed[v])
            continue;
        sz[u] += get_sz(v, u);
    }
    return sz[u];
}

int get_centroid(int u, int p, int cur_sz) {
    for (auto& v : adj[u]) {
        if (v == p || removed[v] || sz[v] * 2 <= cur_sz)
            continue;
        return get_centroid(v, u, cur_sz);
    }
    return u;
}

void dfs_add(int u, int p, int d, int delta) {
    if (d > k)
        return;
    cnt[d] += delta;
    for (auto& v : adj[u]) {
        if (v == p || removed[v])
            continue;
        dfs_add(v, u, d + 1, delta);
    }
}

void get_ans(int u, int p, int d) {
    if (d > k)
        return;
    total_paths += cnt[k - d];
    for (auto& v : adj[u]) {
        if (v == p || removed[v])
            continue;
        get_ans(v, u, d + 1);
    }
}

int decomp(int u) {
    int comp_size = get_sz(u, -1);
    u = get_centroid(u, -1, comp_size);

    cnt[0] = 1;  // Centroid itself is at distance 0

    for (auto& v : adj[u]) {
        if (removed[v])
            continue;
        get_ans(v, u, 1);
        dfs_add(v, u, 1, 1);
    }

    // Clean up cnt array for the current centroid's component
    for (auto& v : adj[u]) {
        if (removed[v])
            continue;
        dfs_add(v, u, 1, -1);
    }
    cnt[0] = 0;

    removed[u] = 1;
    for (auto& v : adj[u]) {
        if (removed[v])
            continue;
        decomp(v);
    }
    return u;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> k;
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    decomp(1);

    cout << total_paths << "\n";

    return 0;
}