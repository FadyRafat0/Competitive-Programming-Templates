#include <bits/stdc++.h>
using namespace std;

/*
  Persistent Segment Tree (Explicit Build, Pointer-Based)
  -------------------------------------------------------
  - build(l, r): Initializes full tree structure in O(N).
  - update(node, l, r, idx, s): Creates new path with +s at idx in O(log N).
  - query(node, l, r, s, e): Evaluates range sum [s, e] on version 'node' in O(log N).
*/

struct Node {
    long long s;
    Node *l = nullptr, *r = nullptr;
    Node(long long s = 0) : s(s) {}
};

Node* leaf(long long s) {
    return new Node(s);
}

Node* merge(Node* l, Node* r) {
    Node* ret = new Node();
    ret->l = l;
    ret->r = r;
    ret->s = l->s + r->s;
    return ret;
}

// Builds initial tree of size [l ... r]
Node* build(int l, int r) {
    if (l == r)
        return leaf(0);
    int md = (l + r) / 2;
    return merge(build(l, md), build(md + 1, r));
}

// Returns: New root with +s added to element at index 'idx'
// For point assignment (= s): change `leaf(s + node->s)` to `leaf(s)`
Node* update(Node* node, int l, int r, int idx, long long s) {
    if (l == r)
        return leaf(s + node->s);
    int md = (l + r) / 2;
    if (idx <= md)
        return merge(update(node->l, l, md, idx, s), node->r);
    return merge(node->l, update(node->r, md + 1, r, idx, s));
}

// Default: 0
// Returns: Sum of elements in range [s, e]
int query(Node* node, int l, int r, int s, int e) {
    if (l > e || r < s)
        return 0;
    if (l >= s && r <= e)
        return node->s;
    int md = (l + r) / 2;
    return query(node->l, l, md, s, e) + query(node->r, md + 1, r, s, e);
}