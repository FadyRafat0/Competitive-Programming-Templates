#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - Default: Maximizes m * x + c.
  - To find minimum:
      * Call add(-m, -c)
      * Query with -query(x)
  - Coordinates / Slopes: Supports arbitrary non-monotonic insertions and queries in O(log N).
  - Overflow: Uses long long with floored integer division.
*/

struct Line {
    long long m, c;
    mutable long long p;
    bool operator<(const Line& o) const {
        return m < o.m;
    }
    bool operator<(const long long& x) const {
        return p < x;
    }
};

struct CHT : multiset<Line, less<>> {
    const long long Inf = numeric_limits<long long>::max();

    // Floored integer division
    long long div(long long a, long long b) {
        return a / b - ((a ^ b) < 0 && a % b);
    }

    // Calculates intersection x-coordinate and updates line span
    bool isect(iterator x, iterator y) {
        if (y == end()) {
            x->p = Inf;
            return false;
        }
        if (x->m == y->m)
            x->p = x->c > y->c ? Inf : -Inf;
        else
            x->p = div(y->c - x->c, x->m - y->m);
        return x->p >= y->p;
    }

    // Inserts a new line y = m * x + c
    void add(long long m, long long c) {
        auto z = insert({m, c, 0}), y = z++, x = y;
        while (isect(y, z))
            z = erase(z);
        if (x != begin() && isect(--x, y))
            isect(x, y = erase(y));
        while ((y = x) != begin() && (--x)->p >= y->p)
            isect(x, erase(y));
    }

    // Queries the maximum value of m * x + c
    long long query(long long x) {
        if (empty())
            return 0;
        auto l = *lower_bound(x);
        return (x * l.m + l.c);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int q;
    cin >> q;

    CHT cht;

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            long long m, c;
            cin >> m >> c;
            cht.add(m, c);
        } else {
            long long x;
            cin >> x;
            cout << cht.query(x) << "\n";
        }
    }

    return 0;
}