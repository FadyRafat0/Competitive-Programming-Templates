#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 0-based indexing for all range queries [st ... en] where 0 <= st <= en < sz.
  - Tree size: Uses power of 2 expansion m >= n (allocated 2 * m nodes).
  - Lazy propagation:
      * Range Add + Range Sum requires scaling lazy values by segment length (r - l + 1).
      * Always use long long to prevent overflow on sum and lazy values.
  - Skip node: Identity element for merging (sum = 0).
*/

struct Node {
    long long val = 0;
};

struct lazySegTree {
    vector<Node> tree;
    vector<long long> lazy;
    Node skip;
    int sz;

    lazySegTree(int n) {
        sz = n;
        int m = 1;
        while (m <= n)
            m *= 2;
        tree.resize(m * 2);
        lazy.resize(m * 2, 0);
        skip.val = 0;
    }

    Node single(long long val) {
        Node ret;
        ret.val = val;
        return ret;
    }

    Node merge(Node l, Node r) {
        Node ret;
        ret.val = l.val + r.val;
        return ret;
    }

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

    void prop(int node, int l, int r) {
        if (!lazy[node])
            return;
        tree[node].val += (r - l + 1) * lazy[node];
        if (l != r) {
            lazy[node * 2] += lazy[node];
            lazy[node * 2 + 1] += lazy[node];
        }
        lazy[node] = 0;
    }

    void update(int node, int l, int r, int idx, long long val) {
        prop(node, l, r);
        if (l > idx || r < idx)
            return;
        if (l == r) {
            tree[node] = single(val);
            return;
        }
        int md = (l + r) / 2;
        update(node * 2, l, md, idx, val);
        update(node * 2 + 1, md + 1, r, idx, val);
        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    void update(int idx, long long val) {
        update(1, 0, sz - 1, idx, val);
    }

    void update_range(int node, int l, int r, int st, int en, long long val) {
        prop(node, l, r);
        if (l > en || r < st)
            return;
        if (l >= st && r <= en) {
            lazy[node] += val;
            prop(node, l, r);
            return;
        }
        int md = (l + r) / 2;
        update_range(node * 2, l, md, st, en, val);
        update_range(node * 2 + 1, md + 1, r, st, en, val);
        tree[node] = merge(tree[node * 2], tree[node * 2 + 1]);
    }

    void update_range(int st, int en, long long val) {
        update_range(1, 0, sz - 1, st, en, val);
    }

    Node query(int node, int l, int r, int st, int en) {
        prop(node, l, r);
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
    cin >> n >> q;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    lazySegTree st(n);
    st.build(1, 0, n - 1, a);

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int l, r;
            long long v;
            cin >> l >> r >> v;
            st.update_range(l, r, v);
        } else {
            int l, r;
            cin >> l >> r;
            cout << st.query(l, r).val << "\n";
        }
    }

    return 0;
}