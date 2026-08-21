#include <bits/stdc++.h>
using namespace std;

/*
  INDEXING CONVENTIONS:
  ---------------------
  - Array & Queries: 0-BASED [0 ... N - 1].
  - Query Range: Inclusive [l, r].

  APPLICABILITY & COMPLEXITY:
  ---------------------------
  - Works for idempotent functions: min, max, gcd, bitwise AND/OR.
  - Build Time:  O(N log N)
  - Query Time:  O(1)
  - Space:       O(N log N)
*/

// 0->Based
struct SparseTable {
    vector<vector<int>> table;
    vector<int> lg;

    // Operation to compute
    // For Max: return max(a, b);
    // For GCD: return std::gcd(a, b);
    int merge(int a, int b) {
        return min(a, b);
    }

    // 0->Based
    // Builds table in O(N log N)
    SparseTable(const vector<int>& v) {
        int n = v.size();
        lg = vector<int>(n + 5);
        for (int i = 2; i <= n; ++i)
            lg[i] = lg[i / 2] + 1;

        table = vector<vector<int>>(n + 5, vector<int>(lg[n] + 5));
        for (int i = 0; i < n; ++i)
            table[i][0] = v[i];

        for (int sz = 1; sz <= lg[n]; ++sz)
            for (int i = 0; i + (1 << sz) - 1 < n; ++i)
                table[i][sz] = merge(table[i][sz - 1], table[i + (1 << (sz - 1))][sz - 1]);
    }

    // 0->Based
    // Returns: result of merge over range [l ... r] in O(1)
    int query(int l, int r) {
        int x = lg[r - l + 1];
        return merge(table[l][x], table[r - (1 << x) + 1][x]);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    if (!(cin >> n >> q))
        return 0;

    vector<int> a(n);
    for (int i = 0; i < n; ++i)
        cin >> a[i];

    SparseTable st(a);

    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << st.query(l, r) << "\n";
    }

    return 0;
}