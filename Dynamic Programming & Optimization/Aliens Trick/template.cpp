#include <bits/stdc++.h>
using namespace std;

/*
  Aliens Trick / WQS Binary Search
  --------------------------------
  - Applicability: Objective function f(k) must be concave (max) or convex (min).
  - Penalty (lambda): Deducted/added every time a unit/segment is chosen.
  - Tie-breaking: On equal profit, minimize the count of items used (store -cnt in pair).
  - Search Bounds:
      * st = 0      -> "AT MOST K" (taking 0 items allowed)
      * st = -1e14  -> "EXACTLY K" (forces taking negative-yield choices)
      * en = 1e14   -> High penalty ensuring 0 items are chosen
  - Refund: ans = cur_ans + (__int128_t)lambda * k
*/

// DP function given penalty lambda
// Returns: {optimal_profit, -items_used}
pair<long long, int> evaluate(long long lambda) {
    // TODO: Implement problem-specific DP here
    // Incur penalty (-lambda) and decrement count (-1) whenever a new item/segment is taken.
    return {0, 0};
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