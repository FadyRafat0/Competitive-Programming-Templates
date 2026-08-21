#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 0-based indexing for array indices and query ranges [l, r].
  - Block size: SQ = ceil(N / sqrt(Q)) or ~450 for N, Q <= 2e5.
  - Sorting optimization: Alternating parity check (l / SQ % 2) reduces right-pointer zigzag
  movement by ~50%.
  - Complexity: O((N + Q) * sqrt(N) * T_add_rem), where T_add_rem is O(1).
*/

const int SQ = 450;
const int MAX_VAL = 1e6 + 5;

struct Q {
    int l, r, i;
    bool operator<(const Q& o) const {
        if (l / SQ != o.l / SQ)
            return l / SQ < o.l / SQ;
        return (l / SQ % 2 == 0 ? r < o.r : o.r < r);
    }
};

vector<int> a;
int freq[MAX_VAL];
int distinct_cnt = 0;

void add(int i) {
    if (++freq[a[i]] == 1) {
        distinct_cnt++;
    }
}

void rem(int i) {
    if (--freq[a[i]] == 0) {
        distinct_cnt--;
    }
}

vector<int> MO(vector<Q>& mo) {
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

        ret[i] = distinct_cnt;
    }

    return ret;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, q;
    cin >> n >> q;

    a.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    vector<Q> queries(q);
    for (int i = 0; i < q; ++i) {
        cin >> queries[i].l >> queries[i].r;
        queries[i].i = i;
    }

    vector<int> answers = MO(queries);

    for (int i = 0; i < q; ++i) {
        cout << answers[i] << "\n";
    }

    return 0;
}