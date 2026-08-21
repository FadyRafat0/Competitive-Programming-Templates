#include <bits/stdc++.h>
using namespace std;

/*
  Dynamic / Implicit Lazy Segment Tree (Range Set, Range Sum)
  -----------------------------------------------------------
  - Universe: Coordinates in [1, 10^9] without coordinate compression.
  - Operations:
      * update(l, r): Sets all values in [l, r] to 1 in O(log MX).
      * query(l, r): Returns the count of 1s in [l, r] in O(log MX).
  - Memory: O(Q log MX) nodes dynamically allocated up to SZ.
  - Multi-test Reset: seg.init() clears previously allocated nodes in O(root).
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

    void init() {
        for (int i = 1; i <= root; ++i) {
            tree[i] = Node();
            L[i] = R[i] = lazy[i] = 0;
        }
        root = 1;
    }

    // Edit With Your Operation
    Node merge(Node l, Node r) {
        return Node(l.val + r.val);
    }

    void extend(int node) {
        if (!L[node]) {
            L[node] = ++root;
            R[node] = ++root;
        }
    }

    // Edit With Your Operation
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
            // Edit With Your Operation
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
};