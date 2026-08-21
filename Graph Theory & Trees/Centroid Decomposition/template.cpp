#include <bits/stdc++.h>
using namespace std;

/*
  Centroid Decomposition (Divide and Conquer on Trees)
  ---------------------------------------------------
  - Tree size: N up to 1e5 (or 2e5).
  - Depth of Centroid Tree: <= log2(N).
  - Complexity: O(N log N) overall when subproblem queries run in O(comp_size).
  - Reset Rule: Always revert modifications with delta = -1 to keep O(comp_size) per centroid.
*/

int const N = 1e5 + 5;
int n, removed[N], sz[N];
vector<int> adj[N];

// Computes subtree sizes within the current active component
int get_sz(int u, int p) {
    sz[u] = 1;
    for (auto& v : adj[u]) {
        if (v == p || removed[v])
            continue;
        sz[u] += get_sz(v, u);
    }
    return sz[u];
}

// Finds the centroid of the component (subtree size <= cur_sz / 2 in all directions)
int get_centroid(int u, int p, int cur_sz) {
    for (auto& v : adj[u]) {
        if (v == p || removed[v] || sz[v] * 2 <= cur_sz)
            continue;
        return get_centroid(v, u, cur_sz);
    }
    return u;
}

// Updates/adds paths from subtree of child v to current centroid state
void dfs_add(int u, int p, int delta) {
    for (auto& v : adj[u]) {
        if (v == p || removed[v])
            continue;
        dfs_add(v, u, delta);
    }
}

// Queries paths passing through the centroid
void get_ans(int u, int p) {
    for (auto& v : adj[u]) {
        if (v == p || removed[v])
            continue;
        get_ans(v, u);
    }
}

// Main recursive centroid decomposition function
int decomp(int u) {
    int comp_size = get_sz(u, -1);
    u = get_centroid(u, -1, comp_size);

    for (auto& v : adj[u]) {
        if (removed[v])
            continue;
        get_ans(v, u);
        dfs_add(v, u, 1);
    }
    for (auto& v : adj[u]) {
        if (removed[v])
            continue;
        dfs_add(v, u, -1);
    }

    removed[u] = 1;
    for (auto& v : adj[u]) {
        if (removed[v])
            continue;
        // int child_centroid = decomp(v);
        // par[child_centroid] = u; // If building explicit centroid tree
        decomp(v);
    }
    return u;
}