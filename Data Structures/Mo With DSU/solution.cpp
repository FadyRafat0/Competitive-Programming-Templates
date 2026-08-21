#include <bits/stdc++.h>
using namespace std;

/*
  INDEXING CONVENTIONS:
  ---------------------
  - Vertices (DSU): 1-BASED (1 to N).
  - Edges (u[], v[]): 0-BASED (0 to M - 1).
  - Query Ranges [l, r]: 0-BASED over edge indices [0 ... M - 1].
  - Query IDs (q.i): 0-BASED (0 to Q - 1).
  - Output Vector: 0-BASED (size Q).
*/

const int SQ = 450;
const int N = 2e5 + 5;

// [1-BASED] Disjoint Set Union with Rollback (No Path Compression)
struct DSU {
    vector<int> par, sz;
    int comp;
    stack<array<int, 4>> st;

    // n: number of vertices (1-based: 1..n)
    DSU(int n) {
        par = sz = vector<int>(n + 1);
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

// [0-BASED] Query structure over edges
struct Q {
    int l, r, i;  // l, r: 0-based edge indices | i: 0-based query index
    bool operator<(const Q& o) const {
        if (l / SQ != o.l / SQ)
            return l / SQ < o.l / SQ;
        return r < o.r;
    }
};

// [0-BASED] Edge storage: edge i connects u[i] and v[i] (1-based vertices)
int u[N], v[N], n, m, q;

// [0-BASED Input & Output] Rollback Mo's execution
vector<int> MO(vector<Q>& queries) {
    sort(queries.begin(), queries.end());
    vector<int> ret(queries.size());

    DSU dsu(n);                  // 1-based vertices: 1..n
    int cur_block = -1, R = -1;  // 0-based right pointer over edge indices

    for (auto& qry : queries) {
        int block = qry.l / SQ;

        // Transition to a new query block
        if (block != cur_block) {
            while (!dsu.st.empty())
                dsu.rollBack();
            cur_block = block;
            R = (block + 1) * SQ - 1;  // 0-based start for right pointer
        }

        // Advance 0-based right pointer
        while (R < qry.r) {
            ++R;
            dsu.merge(u[R], v[R]);
        }

        // Temporarily merge edges in the current block
        int snapshot = (int)dsu.st.size();
        int lst = min(qry.r, (block + 1) * SQ - 1);
        for (int j = qry.l; j <= lst; ++j)
            dsu.merge(u[j], v[j]);

        // Record answer for original 0-based query index
        ret[qry.i] = dsu.comp;

        // Revert temporary block merges
        while ((int)dsu.st.size() > snapshot)
            dsu.rollBack();
    }
    return ret;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m >> q;

    // Read edges: 0-based edge indices, 1-based endpoints
    for (int i = 0; i < m; ++i) {
        cin >> u[i] >> v[i];
    }

    // Read queries: 0-based edge ranges [l, r]
    vector<Q> queries(q);
    for (int i = 0; i < q; ++i) {
        cin >> queries[i].l >> queries[i].r;
        queries[i].i = i;
    }

    vector<int> ans = MO(queries);

    for (int i = 0; i < q; ++i) {
        cout << ans[i] << "\n";
    }

    return 0;
}