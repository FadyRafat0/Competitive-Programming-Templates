#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Coordinate Range: [1, MX] with MX = 10^9.
  - Node Allocation: SZ = N * 70 is sufficient for ~2e5 updates over [1, 10^9] (each update
  allocates <= 2 * 30 nodes).
  - Lazy Propagation: Range assignment (sets all points in [l, r] to 1 / active).
  - Multiple testcases: ALWAYS call seg.init() to reset tree state without large memset overhead.
*/

const int MX = 1e9, N = 2e5 + 5, SZ = N * 70;

struct Node {
    int val{};
    Node() {}
    Node(int x) : val(x) {}
};

struct LazySegmentTree {
    Node tree[SZ];
    int L[SZ], R[SZ], lazy[SZ], root = 1;

    // Reset for multiple test cases in O(allocated_nodes)
    void init() {
        for (int i = 1; i <= root; ++i) {
            tree[i] = Node();
            L[i] = R[i] = lazy[i] = 0;
        }
        root = 1;
    }

    Node merge(Node l, Node r) {
        return Node(l.val + r.val);
    }

    void extend(int node) {
        if (!L[node]) {
            L[node] = ++root;
            R[node] = ++root;
        }
    }

    void propagate(int l, int r, int node) {
        if (!lazy[node])
            return;

        tree[node].val = r - l + 1;

        if (l != r) {
            extend(node);
            lazy[L[node]] = 1;
            lazy[R[node]] = 1;
        }
        lazy[node] = 0;
    }

    void update(int l, int r, int node, int lq, int rq) {
        extend(node);
        propagate(l, r, node);

        if (l > rq || r < lq)
            return;
        if (l >= lq && r <= rq) {
            lazy[node] = 1;
            propagate(l, r, node);
            return;
        }

        int mid = l + (r - l) / 2;
        update(l, mid, L[node], lq, rq);
        update(mid + 1, r, R[node], lq, rq);
        tree[node] = merge(tree[L[node]], tree[R[node]]);
    }

    Node query(int l, int r, int node, int lq, int rq) {
        if (!node || l > rq || r < lq)
            return Node(0);

        propagate(l, r, node);

        if (l >= lq && r <= rq)
            return tree[node];

        int mid = l + (r - l) / 2;
        return merge(query(l, mid, L[node], lq, rq), query(mid + 1, r, R[node], lq, rq));
    }

    void update(int l, int r) {
        update(1, MX, 1, l, r);
    }

    int query(int l, int r) {
        return query(1, MX, 1, l, r).val;
    }
} seg;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    cin >> q;

    while (q--) {
        int type, l, r;
        cin >> type >> l >> r;

        if (type == 1) {
            seg.update(l, r);
        } else {
            cout << seg.query(l, r) << "\n";
        }
    }

    return 0;
}