#include <bits/stdc++.h>
using namespace std;

/*
  Divide and Conquer DP Optimization
  -----------------------------------
  - Condition: opt(i, j) <= opt(i, j + 1) (Quadrangle Inequality / Monotonicity).
  - Indexing: 1-based indexing for states [1 ... n].
  - Complexity: O(M * N log N) overall, assuming C(i, j) runs in O(1).
*/

int n, m;
vector<long long> dp_before, dp_cur;

long long C(int i, int j) {
    // TODO: Implement cost function for range [i, j]
    return 0;
}

// Computes dp_cur[l ... r] (inclusive)
void compute(int l, int r, int optl, int optr) {
    if (l > r)
        return;

    int mid = (l + r) >> 1;
    pair<long long, int> best = {LLONG_MAX, -1};

    for (int k = optl; k <= min(mid, optr); k++) {
        best = min(best, {dp_before[k - 1] + C(k, mid), k});
    }

    dp_cur[mid] = best.first;
    int opt = best.second;

    compute(l, mid - 1, optl, opt);
    compute(mid + 1, r, opt, optr);
}

long long calc() {
    dp_before.assign(n + 1, 0);
    dp_cur.assign(n + 1, 0);

    // Base case: 1 subarray
    for (int i = 1; i <= n; i++)
        dp_before[i] = C(1, i);

    // Transitions for 2 to m subarrays
    for (int i = 1; i < m; i++) {
        compute(1, n, 1, n);
        dp_before = dp_cur;
    }

    return dp_before[n];
}