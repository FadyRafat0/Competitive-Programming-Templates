#include <bits/stdc++.h>
using namespace std;

/*
  Dynamic / Implicit Segment Tree (Point Update, Range Sum)
  ---------------------------------------------------------
  - Universe: Coordinates in [1, 10^9] without coordinate compression.
  - Complexity:
      * Point Update: O(log MX) time and memory.
      * Range Query:  O(log MX) time.
  - Memory: Up to SZ = N * 70 nodes dynamically created as needed.
  - Multi-test Reset: seg.init() clears previously allocated nodes in O(root).
*/

const int MX = 1e9, N = 2e5 + 5, SZ = N * 70;

struct Node {
    int val{};
    Node() {}
    Node(int x) : val(x) {}
};

struct SegmentTree {
    Node tree[SZ];
    int L[SZ], R[SZ], root = 1;

    void init() {
        for (int i = 1; i <= root; ++i) {
            tree[i] = Node();
            L[i] = R[i] = 0;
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

    void update(int l, int r, int node, int idx, int val) {
        if (l == r) {
            // Edit With Your Operation
            tree[node].val += val;
            return;
        }
        extend(node);
        int mid = l + (r - l) / 2;
        if (idx <= mid)
            update(l, mid, L[node], idx, val);
        else
            update(mid + 1, r, R[node], idx, val);
        tree[node] = merge(tree[L[node]], tree[R[node]]);
    }

    Node query(int l, int r, int node, int lq, int rq) {
        if (!node || l > rq || r < lq)
            return Node(0);
        if (l >= lq && r <= rq)
            return tree[node];
        int mid = l + (r - l) / 2;
        return merge(query(l, mid, L[node], lq, rq), query(mid + 1, r, R[node], lq, rq));
    }

    void update(int idx, int val) {
        update(1, MX, 1, idx, val);
    }

    int query(int l, int r) {
        return query(1, MX, 1, l, r).val;
    }
};