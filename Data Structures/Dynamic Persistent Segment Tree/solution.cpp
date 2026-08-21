#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Range Coordinate: [1, MX] with MX = 10^9 (no coordinate compression needed).
  - Versioning: root[i] represents the segment tree after inserting the first i elements.
  - Memory: Each point update creates O(log MX) new nodes. For N = 2e5 and MX = 1e9, ~6e6 nodes are
  allocated.
  - Subarray query [L, R]: Evaluated by taking differences between version roots: roots[R] - roots[L
  - 1].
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
    // Edit With Your Operation
    ret->sum = S(l) + S(r);
    return ret;
}

Node* update(Node* node, int l, int r, int idx, int val) {
    if (l == r) {
        // Edit With Your Operation
        return leaf(val + S(node));
    }
    int md = l + (r - l) / 2;
    if (idx <= md)
        return merge(update(L(node), l, md, idx, val), R(node));
    return merge(L(node), update(R(node), md + 1, r, idx, val));
}

int query(Node* cur, Node* prv, int l, int r, int s, int e) {
    if (!cur && !prv)
        return 0;
    if (l > e || r < s)
        return 0;
    // Edit With Your Operation
    if (l >= s && r <= e)
        return S(cur) - S(prv);
    int md = l + (r - l) / 2;

    // Edit With Your Operation
    return query(L(cur), L(prv), l, md, s, e) + query(R(cur), R(prv), md + 1, r, s, e);
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    vector<Node*> roots(n + 1, nullptr);

    for (int i = 1; i <= n; ++i) {
        int x;
        cin >> x;
        roots[i] = update(roots[i - 1], 1, MX, x, 1);
    }

    while (q--) {
        int l, r, x, y;
        cin >> l >> r >> x >> y;
        cout << query(roots[r], roots[l - 1], 1, MX, x, y) << "\n";
    }

    return 0;
}