#include <bits/stdc++.h>
using namespace std;

/*
  1D Fenwick Tree (Binary Indexed Tree)
  -------------------------------------
  - Point Update, Range Query.
  - Indexing: 1-based indexing [1 ... n].
  - Complexity:
      * Space: O(N)
      * Time: O(log N) per update and query.
*/

struct Fenwick {
    vector<long long> tree;
    int n;

    Fenwick(int m) {
        n = m;
        tree.assign(n + 1, 0);
    }

    void update(int i, long long x) {
        for (; i <= n; i += i & -i)
            tree[i] += x;
    }

    long long query(int i) {
        long long ret = 0;
        for (; i > 0; i -= i & -i)
            ret += tree[i];
        return ret;
    }

    long long getAns(int l, int r) {
        return query(r) - query(l - 1);
    }
};