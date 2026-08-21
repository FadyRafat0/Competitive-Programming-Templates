#include <bits/stdc++.h>
using namespace std;

/*
  Dynamic Convex Hull Trick (LineContainer)
  -----------------------------------------
  - Maximizes: m * x + c over all inserted lines.
  - Minimization:
      * Insert: add(-m, -c)
      * Query:  -query(x)
  - Time Complexity: O(log N) per add and query.
  - Line ordering: Slopes and query points do NOT need to be sorted.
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

    long long div(long long a, long long b) {
        return a / b - ((a ^ b) < 0 && a % b);
    }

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

    void add(long long m, long long c) {
        auto z = insert({m, c, 0}), y = z++, x = y;
        while (isect(y, z))
            z = erase(z);
        if (x != begin() && isect(--x, y))
            isect(x, y = erase(y));
        while ((y = x) != begin() && (--x)->p >= y->p)
            isect(x, erase(y));
    }

    long long query(long long x) {
        if (empty())
            return 0;
        auto l = *lower_bound(x);
        return (x * l.m + l.c);
    }
};