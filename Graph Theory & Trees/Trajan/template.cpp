#include <bits/stdc++.h>
using namespace std;

/*
  Tarjan's Bridges, Cut Vertices & Bridge Tree (2-ECC)
  ----------------------------------------------------
  * INDEXING:
      - All vertices: 1-BASED [1 ... n].
      - Component IDs (id[u]): 1-BASED [1 ... cur_id].
      - comp[num]: Vector of vertices in 2-ECC component num [1 ... cur_id].
      - bridge_adj[num]: Condensed Bridge Tree adjacency [1 ... cur_id].
      - art[u]: Boolean flag (true if u is an articulation point).
      - bridges: List of all {u, v} bridge edges.
  * COMPLEXITY: O(V + E) time, O(V + E) memory.
*/

// 1->Based
struct Tarjan {
    int n, cur_id;  // Total 2-ECC components = cur_id
    vector<vector<int>> adj, bridge_adj, comp;
    vector<bool> used, art;
    vector<int> id, dis, low;
    vector<pair<int, int>> bridges;

    // 1->Based
    // DFS 1: Computes dis, low, bridges, and articulation points
    void dfs(int u, int p, int& timer) {
        used[u] = true;
        dis[u] = low[u] = ++timer;
        bool par_skip = false;
        int childs = 0;

        for (auto& v : adj[u]) {
            if (v == p && !par_skip) {
                par_skip = true;
                continue;  // Handles multi-edges between u and p
            }
            if (used[v]) {
                low[u] = min(low[u], dis[v]);
            } else {
                dfs(v, u, timer);
                ++childs;
                low[u] = min(low[u], low[v]);

                // Bridge condition
                if (low[v] > dis[u]) {
                    bridges.push_back({u, v});
                }

                // Articulation point condition (non-root)
                if (p != -1 && low[v] >= dis[u]) {
                    art[u] = true;
                }
            }
        }

        // Articulation point condition (root)
        if (p == -1 && childs > 1) {
            art[u] = true;
        }
    }

    // 1->Based
    // DFS 2: Partitions graph into 2-Edge-Connected Components
    void dfs2(int u, int num) {
        id[u] = num;
        comp[num].push_back(u);
        for (auto& v : adj[u]) {
            if (id[v] != -1)
                continue;
            if (low[v] > dis[u]) {  // Bridge edge: create new component
                cur_id++;
                comp.emplace_back();
                dfs2(v, cur_id);
            } else {
                dfs2(v, num);
            }
        }
    }

    // 1->Based
    Tarjan(int n, const vector<vector<int>>& adj)
        : adj(adj),
          n(n),
          used(n + 1, false),
          art(n + 1, false),
          id(n + 1, -1),
          dis(n + 1, 0),
          low(n + 1, 0),
          cur_id(0) {
        int timer = 0;
        comp.emplace_back();  // 1-based padding for comp[0]

        for (int i = 1; i <= n; i++) {
            if (!used[i]) {
                dfs(i, -1, timer);
                cur_id++;
                comp.emplace_back();
                dfs2(i, cur_id);
            }
        }
    }

    // 1->Based
    // Builds the condensed tree where edges are bridges and nodes are 2-ECC components
    void build_tree() {
        bridge_adj.assign(cur_id + 1, vector<int>());
        for (auto& [u, v] : bridges) {
            int x = id[u], y = id[v];
            if (x != y) {
                bridge_adj[x].push_back(y);
                bridge_adj[y].push_back(x);
            }
        }
    }
};