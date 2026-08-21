#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 1-based indexing used: valid indices are [1 ... n].
  - Operations:
      * update(i, x): Adds x to element at index i in O(log N).
      * query(i): Returns prefix sum A[1 ... i] in O(log N).
      * getAns(l, r): Returns range sum A[l ... r] in O(log N).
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

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    Fenwick ft(n);

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int i;
            long long x;
            cin >> i >> x;
            ft.update(i, x);
        } else {
            int l, r;
            cin >> l >> r;
            cout << ft.getAns(l, r) << "\n";
        }
    }

    return 0;
}