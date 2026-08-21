#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Vertices are 0-indexed internally. For 1-based graphs, allocate size N + 1.
  - Dinic's Algorithm runs in:
      * General networks: O(V^2 * E)
      * Unit networks / Bipartite matching: O(E * sqrt(V))
  - Minimum Cut edges can be retrieved using getEdges().
  - Maximum Bipartite Matching edges can be retrieved using getMatchingEdges().
*/

struct Edge {
    int u, v, cap, flow = 0;
    Edge(int u, int v, int cap) : u(u), v(v), cap(cap) {}
};

struct Dinic {
    const long long flow_inf = 1e18;
    vector<Edge> E;
    vector<vector<int>> adj;
    vector<int> level, ptr;
    queue<int> q;
    int n, m = 0, s, t;

    Dinic(int n, int s, int t) : n(n), s(s), t(t) {
        adj.resize(n);
        level.resize(n);
        ptr.resize(n);
    }

    void add_edge(int u, int v, int cap) {
        E.push_back(Edge(u, v, cap));
        E.push_back(Edge(v, u, 0));
        adj[u].push_back(m);
        adj[v].push_back(m + 1);
        m += 2;
    }

    bool bfs() {
        while (!q.empty()) {
            auto u = q.front();
            q.pop();
            for (auto& id : adj[u]) {
                if (E[id].cap == E[id].flow)
                    continue;
                if (level[E[id].v] != -1)
                    continue;
                level[E[id].v] = level[u] + 1;
                q.push(E[id].v);
            }
        }
        return level[t] != -1;
    }

    int dfs(int u, int pushed) {
        if (pushed == 0)
            return 0;
        if (u == t)
            return pushed;
        for (int& cid = ptr[u]; cid < (int)adj[u].size(); ++cid) {
            int id = adj[u][cid];
            int v = E[id].v;
            if (level[u] + 1 != level[v])
                continue;
            int tr = dfs(v, min(pushed, E[id].cap - E[id].flow));
            if (tr == 0)
                continue;
            E[id].flow += tr;
            E[id ^ 1].flow -= tr;
            return tr;
        }
        return 0;
    }

    int flow() {
        int ret = 0;
        while (true) {
            fill(level.begin(), level.end(), -1);
            level[s] = 0;
            q.push(s);
            if (!bfs())
                break;
            fill(ptr.begin(), ptr.end(), 0);
            while (int pushed = dfs(s, flow_inf)) {
                ret += pushed;
            }
        }
        return ret;
    }

    // Returns all cut edges achieving the minimum cut
    vector<pair<int, int>> getEdges() {
        vector<int> srcSide(n, 0);
        queue<int> q_cut;
        q_cut.push(s);
        srcSide[s] = 1;
        while (!q_cut.empty()) {
            int u = q_cut.front();
            q_cut.pop();
            for (auto& id : adj[u]) {
                if (!srcSide[E[id].v] && E[id].flow < E[id].cap) {
                    srcSide[E[id].v] = 1;
                    q_cut.push(E[id].v);
                }
            }
        }
        vector<pair<int, int>> res;
        for (int u = 0; u < n; ++u) {
            if (!srcSide[u])
                continue;
            for (auto& id : adj[u]) {
                if (!srcSide[E[id].v] && E[id].cap > 0)
                    res.push_back({u, E[id].v});
            }
        }
        return res;
    }

    // Retrieves matched pairs for bipartite matching: left in [1, n], right in [n + 1, n + m]
    vector<pair<int, int>> getMatchingEdges(int left_sz, int right_sz) {
        vector<pair<int, int>> ret;
        for (auto& e : E) {
            if (1 <= e.u && e.u <= left_sz && left_sz + 1 <= e.v && e.v <= left_sz + right_sz) {
                if (e.flow > 0) {
                    ret.push_back({e.u, e.v - left_sz});
                }
            }
        }
        return ret;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m, s, t;
    cin >> n >> m >> s >> t;

    Dinic dinic(n + 1, s, t);

    for (int i = 0; i < m; ++i) {
        int u, v, c;
        cin >> u >> v >> c;
        dinic.add_edge(u, v, c);
    }

    cout << dinic.flow() << "\n";

    return 0;
}