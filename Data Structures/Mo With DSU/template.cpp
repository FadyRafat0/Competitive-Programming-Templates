#include <bits/stdc++.h>
using namespace std;

/*
  Rollback Mo's (Add-Only Mo's with DSU)
  --------------------------------------
  * INDEXING MAP:
      - DSU vertices: 1-BASED (1 ... n)
      - Edge arrays u[], v[]: 0-BASED (0 ... m - 1)
      - Query boundaries [l, r]: 0-BASED (0 ... m - 1)
      - Query index i: 0-BASED (0 ... q - 1)
      - Return vector: 0-BASED
  * Complexity: O((M * sqrt(Q) + Q * sqrt(M)) * log N)
  * Block size: SQ = ceil(M / sqrt(Q)) or ~450
*/

const int SQ = 450;
const int N = 2e5 + 5;

// [1-BASED] Vertices
struct DSU {
    vector<int> par, sz;
    int comp;
    stack<array<int, 4>> st;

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

// [0-BASED] Edge Query
struct Q {
    int l, r, i;  // 0-based range [l, r], 0-based query ID i
    bool operator<(const Q& o) const {
        if (l / SQ != o.l / SQ)
            return l / SQ < o.l / SQ;
        return r < o.r;
    }
};

// [0-BASED] Edges containing [1-BASED] vertex endpoints
int u[N], v[N], n, m, q;

// [0-BASED] Takes queries and returns answers in 0-based original order
vector<int> MO(vector<Q>& queries) {
    sort(queries.begin(), queries.end());
    vector<int> ret(queries.size());

    DSU dsu(n);                  // 1-based vertices
    int cur_block = -1, R = -1;  // 0-based edge pointer

    for (auto& qry : queries) {
        int block = qry.l / SQ;

        if (block != cur_block) {
            while (!dsu.st.empty())
                dsu.rollBack();
            cur_block = block;
            R = (block + 1) * SQ - 1;  // 0-based right endpoint of block
        }

        while (R < qry.r) {
            ++R;
            dsu.merge(u[R], v[R]);
        }

        int snapshot = (int)dsu.st.size();
        int lst = min(qry.r, (block + 1) * SQ - 1);
        for (int j = qry.l; j <= lst; ++j)
            dsu.merge(u[j], v[j]);

        ret[qry.i] = dsu.comp;

        while ((int)dsu.st.size() > snapshot)
            dsu.rollBack();
    }
    return ret;
}