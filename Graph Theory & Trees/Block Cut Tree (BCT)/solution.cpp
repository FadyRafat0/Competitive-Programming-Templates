#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 1-based indexing used throughout the graph.
  - Node Allocation: Size must be at least 2 * N + 5 because new IDs (> N) are created for APs.
  - Identification:
      * is_art[u] == 1  -> Original node u is an Articulation Point.
      * art[id[u]] == 1 -> The allocated Block-Cut Tree node is an AP.
      * id[u]           -> Maps original node u to its corresponding BCT node ID.
      * art_adj         -> Adjacency list of the Block-Cut Tree.
*/

struct BCT {
    int n, T, sz;
    vector<int> art, is_art, low, dis, st, id;
    vector<vector<int>> adj, bcc, art_adj;

    void dfs(int u, int p = 0) {
        low[u] = dis[u] = ++T;
        st.push_back(u);
        for (auto v : adj[u]) {
            if (!dis[v]) {
                dfs(v, u);
                low[u] = min(low[u], low[v]);
                if (low[v] >= dis[u]) {  // Found new BCC
                    sz++;
                    int x;
                    do {
                        x = st.back();
                        st.pop_back();
                        bcc[x].push_back(sz);
                    } while (x != v);
                    bcc[u].push_back(sz);
                }
            } else if (v != p) {
                low[u] = min(low[u], dis[v]);
            }
        }
    }

    void build_tree() {
        for (int u = 1; u <= n; u++) {
            if (bcc[u].size() > 1) {  // Articulation Point
                id[u] = ++sz;
                art[id[u]] = 1;  // ID represents AP in the BCT
                is_art[u] = 1;   // Original node is an AP
                for (auto v : bcc[u]) {
                    art_adj[id[u]].push_back(v);
                    art_adj[v].push_back(id[u]);
                }
            } else if (bcc[u].size() == 1) {
                id[u] = bcc[u][0];
            }
        }
    }

    vector<vector<int>> get_bccs() {
        vector<vector<int>> ret;
        vector<vector<int>> temp(sz + 1);
        for (int u = 1; u <= n; ++u) {
            if (bcc[u].empty()) {
                ret.push_back({u});  // Isolated vertex
            }
            for (auto comp : bcc[u]) {
                temp[comp].push_back(u);
            }
        }
        for (int i = 1; i <= sz; ++i) {
            if (!temp[i].empty()) {
                ret.push_back(temp[i]);
            }
        }
        return ret;
    }

    BCT(int n, vector<vector<int>>& adj) : n(n), adj(adj), T(0), sz(0) {
        int max_n = n * 2 + 5;
        art = is_art = low = dis = id = vector<int>(max_n);
        bcc = art_adj = vector<vector<int>>(max_n);
        for (int i = 1; i <= n; ++i) {
            if (!dis[i])
                dfs(i);
        }
        build_tree();
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    BCT bct(n, adj);

    // 1. Output Articulation Points
    vector<int> ap_list;
    for (int i = 1; i <= n; ++i) {
        if (bct.is_art[i]) {
            ap_list.push_back(i);
        }
    }

    cout << ap_list.size();
    for (int u : ap_list) {
        cout << " " << u;
    }
    cout << "\n";

    // 2. Output Biconnected Components
    vector<vector<int>> comps = bct.get_bccs();
    for (auto& c : comps) {
        sort(c.begin(), c.end());
    }
    sort(comps.begin(), comps.end());

    cout << comps.size() << "\n";
    for (auto& c : comps) {
        cout << c.size();
        for (int u : c) {
            cout << " " << u;
        }
        cout << "\n";
    }

    return 0;
}