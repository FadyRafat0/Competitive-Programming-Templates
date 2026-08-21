#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - NO Path Compression: Must NOT use path compression so historical parent pointers remain
  restorable.
  - Complexity: O(log N) per find/merge operation (Union by Size only), O(1) per rollBack.
  - comp: Tracks the total number of connected components dynamically.
  - Stack tracks changes: stores {-1, -1, -1, -1} for redundant merges to match 1-to-1 with rollBack
  calls.
*/

struct DSU {
    vector<int> par, sz;
    int comp;
    stack<array<int, 4>> st;

    DSU(int n) {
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
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    DSU dsu(n);

    while (q--) {
        char type;
        cin >> type;

        if (type == '+') {
            int u, v;
            cin >> u >> v;
            dsu.merge(u, v);
        } else if (type == '-') {
            dsu.rollBack();
        } else {
            cout << dsu.comp << "\n";
        }
    }

    return 0;
}