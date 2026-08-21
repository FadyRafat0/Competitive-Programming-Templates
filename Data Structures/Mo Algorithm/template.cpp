#include <bits/stdc++.h>
using namespace std;

/*
  Mo's Algorithm (Offline Range Query Optimization)
  -------------------------------------------------
  - Order: O(N * sqrt(Q)) states processed offline.
  - Sorting: Uses serpentine / alternating ordering for block-sorting parity.
  - Indexing: 0-based range [l, r].
  - Structure:
      * SQ: sqrt(N) or N / sqrt(Q)
      * add(i): Include element at index i into the active window.
      * rem(i): Remove element at index i from the active window.
*/

const int SQ = 450;

struct Q {
    int l, r, i;
    bool operator<(const Q& o) const {
        if (l / SQ != o.l / SQ)
            return l / SQ < o.l / SQ;
        return (l / SQ % 2 == 0 ? r < o.r : o.r < r);
    }
};

void add(int i) {
    // TODO: Add logic to update answer when including index i
}

void rem(int i) {
    // TODO: Add logic to update answer when excluding index i
}

vector<int> MO(vector<Q> mo) {
    sort(mo.begin(), mo.end());
    vector<int> ret(mo.size());
    int L = 0, R = -1;

    for (auto& [l, r, i] : mo) {
        while (R < r)
            add(++R);
        while (L > l)
            add(--L);
        while (R > r)
            rem(R--);
        while (L < l)
            rem(L++);

        ret[i] = 0;  // TODO: Assign calculated answer for query i
    }

    return ret;
}