#include <bits/stdc++.h>
using namespace std;

/*
  Disjoint Set Union with Rollback (Undo DSU)
  -------------------------------------------
  - Supports: Merging components and reverting the most recent merge operation in LIFO order.
  - Essential for: Divide and Conquer over time (Offline Dynamic Connectivity), Mo's on Trees.
  - Complexity:
      * find / merge: O(log N)
      * rollBack: O(1)
  - Crucial: Never add path compression to this structure.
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