#include <bits/stdc++.h>
using namespace std;

/*
  Block-Cut Tree (BCT)
  --------------------
  - Decomposes an undirected graph into Articulation Points (APs) and Biconnected Components (BCCs).
  - Allocation: Max nodes in BCT <= 2 * N + 5 (BCC nodes + AP nodes).
  - Identification:
      * is_art[u]: 1 if original node u is an AP, 0 otherwise.
      * art[v]: 1 if BCT node v represents an AP.
      * bcc[u]: List of BCC IDs containing original vertex u.
      * art_adj: Adjacency list of the Block-Cut Tree.
      * id[u]: Maps original node u to its representative node in BCT.
  - Complexity: O(N + M) construction time.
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
                art[id[u]] = 1;  // ID is an AP in BCT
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
                ret.push_back({u});  // Isolated node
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