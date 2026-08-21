#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 1-based indexing for both partitions: left set [1 ... n], right set [1 ... m].
  - Complexity: O(V * E) time, O(V + E) memory.
  - Efficient timer optimization avoids resetting the visited array across DFS runs.
*/

struct Kuhn {
    vector<vector<int>> adj;
    vector<int> mt, used;
    int n, m, timer = 0;

    Kuhn(int n, int m) : n(n), m(m) {
        adj.resize(n + 5);
        used.resize(n + 5);
        mt.resize(m + 5, -1);
    }

    void add_edge(int u, int v) {
        adj[u].push_back(v);
    }

    bool try_kuhn(int u) {
        if (used[u] == timer)
            return false;
        used[u] = timer;
        for (auto& v : adj[u]) {
            if (mt[v] == -1 || try_kuhn(mt[v])) {
                mt[v] = u;
                return true;
            }
        }
        return false;
    }

    int max_matching() {
        int ret = 0;
        for (int i = 1; i <= n; i++)
            ++timer, ret += try_kuhn(i);
        return ret;
    }

    vector<pair<int, int>> getMatches() {
        vector<pair<int, int>> ret;
        for (int i = 1; i <= m; i++) {
            if (mt[i] != -1)
                ret.emplace_back(mt[i], i);
        }
        return ret;
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m, e;
    cin >> n >> m >> e;

    Kuhn kuhn(n, m);

    for (int i = 0; i < e; ++i) {
        int u, v;
        cin >> u >> v;
        kuhn.add_edge(u, v);
    }

    int total_matching = kuhn.max_matching();
    cout << total_matching << "\n";

    vector<pair<int, int>> matches = kuhn.getMatches();
    for (auto& [u, v] : matches) {
        cout << u << " " << v << "\n";
    }

    return 0;
}