#include <bits/stdc++.h>
using namespace std;

/*
  INDEXING CONVENTIONS:
  ---------------------
  - Array elements & Query intervals: 0-BASED [0 ... sz - 1].
  - Segment Tree nodes: 1-BASED internally [1 ... 2 * m].

  COMPLEXITY:
  -----------
  - Build:  O(N)
  - Update: O(log N)
  - Query:  O(log N)
  - Space:  O(N)
*/

struct Node {
    long long val = 0;
};

// 0->Based
struct SegTree {
    vector<Node> tree;
    Node skip;  // Identity element for queries outside the range
    int sz;

    SegTree(int n) {
        sz = n;
        int m = 1;
        while (m <= n)
            m *= 2;
        tree.resize(m * 2);
        skip.val = 0;  // Identity element (0 for sum, INF for min, -INF for max)
    }

    // Constructs a node from an array value
    Node single(long long val) {
        Node ret;
        ret.val = val;
        return ret;
    }

    // Merges two child nodes
    // For Min: return Node{min(l.val, r.val)};
    // For Max: return Node{max(l.val, r.val)};
    Node merge(Node l, Node r) {
        Node ret;
        ret.val = l.val + r.val;
        return ret;
    }

    // 0->Based build over array 'a'
    void build(int node, int l, int r, vector<long long>& a) {
        if (l == r) {
            if (l < (int)a.size())
                tree[node] = single(a[l]);
            return;
        }
        int md = (l + r) / 2;
        build(node * 2, l, md, a);
        build(node * 2 + 1, md + 1, r, a);
        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    // 0->Based point update: A[idx] = val
    // For addition (A[idx] += val): change tree[node] = single(tree[node].val + val)
    void update(int node, int l, int r, int idx, long long val) {
        if (l == r) {
            tree[node] = single(val);
            return;
        }
        int md = (l + r) / 2;
        if (idx <= md)
            update(node * 2, l, md, idx, val);
        else
            update(node * 2 + 1, md + 1, r, idx, val);
        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    void update(int idx, long long val) {
        update(1, 0, sz - 1, idx, val);
    }

    // 0->Based range query over [st ... en]
    Node query(int node, int l, int r, int st, int en) {
        if (l > en || r < st)
            return skip;
        if (l >= st && r <= en) {
            return tree[node];
        }
        int md = (l + r) / 2;
        return merge(query(node * 2, l, md, st, en), query(node * 2 + 1, md + 1, r, st, en));
    }

    Node query(int st, int en) {
        return query(1, 0, sz - 1, st, en);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q))
        return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    SegTree st(n);
    st.build(1, 0, n - 1, a);

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int idx;
            long long x;
            cin >> idx >> x;
            st.update(idx, x);
        } else {
            int l, r;
            cin >> l >> r;
            cout << st.query(l, r).val << "\n";
        }
    }

    return 0;
}