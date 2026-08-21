#include <bits/stdc++.h>
using namespace std;

/*
  Persistent Dynamic Segment Tree (Pointer-Based)
  -----------------------------------------------
  - Coordinate Range: [1, MX] up to 10^9 without coordinate compression.
  - Complexity:
      * Update: O(log MX) time and memory per point update.
      * Query: O(log MX) time to query difference between any two versions.
  - Subarray queries: Use roots[R] and roots[L - 1] to query elements in range A[L ... R].
*/

int const MX = 1e9 + 5;

struct Node {
    int sum;
    Node *l = nullptr, *r = nullptr;
    Node(int sum = 0, Node* l = nullptr, Node* r = nullptr) : sum(sum), l(l), r(r) {}
};

Node* L(Node* node) {
    return (node == nullptr ? nullptr : node->l);
}
Node* R(Node* node) {
    return (node == nullptr ? nullptr : node->r);
}
int S(Node* node) {
    return (node == nullptr ? 0 : node->sum);
}

Node* leaf(int sum) {
    return new Node(sum);
}

Node* merge(Node* l, Node* r) {
    Node* ret = new Node();
    ret->l = l;
    ret->r = r;
    ret->sum = S(l) + S(r);
    return ret;
}

// Creates a new version of the segment tree with val added to idx
Node* update(Node* node, int l, int r, int idx, int val) {
    if (l == r)
        return leaf(val + S(node));
    int md = l + (r - l) / 2;
    if (idx <= md)
        return merge(update(L(node), l, md, idx, val), R(node));
    return merge(L(node), update(R(node), md + 1, r, idx, val));
}

// Queries the sum of elements in value range [s, e] added between version prv and cur
int query(Node* cur, Node* prv, int l, int r, int s, int e) {
    if (!cur && !prv)
        return 0;
    if (l > e || r < s)
        return 0;
    if (l >= s && r <= e)
        return S(cur) - S(prv);
    int md = l + (r - l) / 2;
    return query(L(cur), L(prv), l, md, s, e) + query(R(cur), R(prv), md + 1, r, s, e);
}