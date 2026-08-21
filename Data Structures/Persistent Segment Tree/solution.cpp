#include <bits/stdc++.h>
using namespace std;

/*
  INDEXING CONVENTIONS:
  ---------------------
  - Coordinates [l, r]: 1-BASED [1 ... N] (or 0-BASED [0 ... N - 1]).
  - Versions: 0-BASED (version 0 is created by build(1, N)).
  - Complexity:
      * build(1, N): O(N) time and memory.
      * update(): O(log N) time and memory per new version.
      * query():  O(log N) time per version query.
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

// 1->Based (or 0->Based depending on l and r)
// Builds initial tree of size [l ... r] filled with 0s
Node* build(int l, int r) {
    if (l == r)
        return leaf(0);
    int md = (l + r) / 2;
    return merge(build(l, md), build(md + 1, r));
}

// 1->Based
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

// 1->Based
// Default: 0
// Returns: Sum of elements in range [s, e] at the given version node
int query(Node* node, int l, int r, int s, int e) {
    if (l > e || r < s)
        return 0;
    if (l >= s && r <= e)
        return node->s;
    int md = (l + r) / 2;
    return query(node->l, l, md, s, e) + query(node->r, md + 1, r, s, e);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q))
        return 0;

    vector<Node*> versions;
    // Version 0
    versions.push_back(build(1, n));

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int k, idx;
            long long x;
            cin >> k >> idx >> x;
            versions.push_back(update(versions[k], 1, n, idx, x));
        } else {
            int k, l, r;
            cin >> k >> l >> r;
            cout << query(versions[k], 1, n, l, r) << "\n";
        }
    }

    return 0;
}