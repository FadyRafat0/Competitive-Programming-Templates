#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Applicability: Monotonicity of optimal split points: opt(i, j) <= opt(i, j + 1).
  - 1-based indexing used for array elements and DP transitions.
  - Complexity: Reduces standard O(M * N^2) DP to O(M * N log N).
  - Cost function C(i, j) should ideally be evaluated in O(1) (e.g. using prefix sums).
*/

int n, m;
vector<long long> a, pref;
vector<long long> dp_before, dp_cur;

// Cost function: sum of elements from index i to j squared
long long C(int i, int j) {
    long long sum = pref[j] - pref[i - 1];
    return sum * sum;
}

// Computes dp_cur[l ... r] where optimal transition point lies in [optl ... optr]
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

    for (int i = 1; i <= n; i++)
        dp_before[i] = C(1, i);

    for (int i = 1; i < m; i++) {
        compute(1, n, 1, n);
        dp_before = dp_cur;
    }

    return dp_before[n];
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> m;
    a.resize(n + 1);
    pref.assign(n + 1, 0);

    for (int i = 1; i <= n; ++i) {
        cin >> a[i];
        pref[i] = pref[i - 1] + a[i];
    }

    cout << calc() << "\n";

    return 0;
}