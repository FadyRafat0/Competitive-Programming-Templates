#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Alphabet: N/A
  - Cost function f(k) is concave (diminishing returns).
  - Tie-breaking: On equal profit, minimize items taken (-cnt in pair).
  - Bounds:
      * st = 0      -> "AT MOST K"
      * st = -1e14  -> "EXACTLY K"
      * en = 1e14   -> Forces 0 items
  - Refund: ans = cur_ans + (__int128_t)lambda * k
*/

int n, k;
vector<long long> a;

// DP function given penalty lambda
// Returns: {optimal_profit, -items_used}
pair<long long, int> evaluate(long long lambda) {
    // dp0: max profit ending outside a subarray
    // dp1: max profit currently extending a subarray
    pair<long long, int> dp0 = {0, 0};
    pair<long long, int> dp1 = {-1e18, 0};

    for (int i = 0; i < n; ++i) {
        pair<long long, int> new_dp0 = max(dp0, dp1);

        // Start a new subarray: incur lambda penalty, record choice (-1 to count)
        pair<long long, int> start_new = {dp0.first + a[i] - lambda, dp0.second - 1};
        // Extend existing subarray: no penalty
        pair<long long, int> extend = {dp1.first + a[i], dp1.second};

        pair<long long, int> new_dp1 = max(start_new, extend);

        dp0 = new_dp0;
        dp1 = new_dp1;
    }

    return max(dp0, dp1);
}

long long aliens(int k, bool at_most = true) {
    long long st = (at_most ? 0 : -1e14);
    long long en = 1e14;
    long long md;
    __int128_t ans = 0;

    while (st <= en) {
        md = st + (en - st) / 2;

        auto [cur_ans, cnt] = evaluate(md);
        int used = -cnt;  // Items used

        if (used > k) {
            // Penalty too weak, took too many items
            st = md + 1;
        } else {
            // Valid state: refund penalty for k items
            ans = cur_ans + (__int128_t)md * k;
            en = md - 1;  // Try smaller penalty to resolve collinear points
        }
    }

    return (long long)ans;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    cin >> n >> k;
    a.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    cout << aliens(k, true) << "\n";

    return 0;
}