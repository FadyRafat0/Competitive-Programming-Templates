#include <bits/stdc++.h>
using namespace std;

/*
  Segment Tree (Point Update, Range Query)
  ----------------------------------------
  * INDEXING:
      - All queries and updates are 0-BASED [0 ... sz - 1].
  * COMPLEXITY:
      - Build:  O(N)
      - Update: O(log N)
      - Query:  O(log N)
  * CUSTOMIZATION:
      - Edit Node struct for multi-variable state.
      - Set 'skip' in constructor as identity value.
      - Edit merge() for Sum / Min / Max / GCD.
*/

struct Node {
    long long val = 0;
};

// 0->Based
struct SegTree {
    vector<Node> tree;
    Node skip;  // Identity element
    int sz;

    SegTree(int n) {
        sz = n;
        int m = 1;
        while (m <= n)
            m *= 2;
        tree.resize(m * 2);
        skip.val = 0;  // TODO: Change identity (0 for sum, 1e18 for min, -1e18 for max)
    }

    // 0->Based
    Node single(long long val) {
        Node ret;
        ret.val = val;
        return ret;
    }

    // Merges left and right child nodes
    Node merge(Node l, Node r) {
        Node ret;
        ret.val = l.val + r.val;  // TODO: Change operation (+, min, max, gcd)
        return ret;
    }

    // 0->Based
    // Builds tree over input array a in O(N)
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

    // 0->Based
    // Sets A[idx] = val in O(log N)
    // For addition (A[idx] += val): change to `single(tree[node].val + val)`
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

    // 0->Based
    // Queries range [st ... en] in O(log N)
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