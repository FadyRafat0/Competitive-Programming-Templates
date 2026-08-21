#include <bits/stdc++.h>
using namespace std;

/*
  NOTES:
  - 1-based coordinates: (x, y) where 1 <= x, y < N.
  - Supports 2D Range Update and 2D Range Sum Query in O(log N * log N).
  - Uses difference arrays M and A to track linear coefficients:
      sum(x, y) = M * x * y + A_x * y + A_y * x + const
*/

const int N = 1010;

struct Fenwick2D {
    long long M[N][N][2], A[N][N][2];

    Fenwick2D() {
        memset(M, 0, sizeof M);
        memset(A, 0, sizeof A);
    }

    void upd2(long long t[N][N][2], int x, int y, long long mul, long long add) {
        for (int i = x; i < N; i += i & -i) {
            for (int j = y; j < N; j += j & -j) {
                t[i][j][0] += mul;
                t[i][j][1] += add;
            }
        }
    }

    void upd1(int x, int y1, int y2, long long mul, long long add) {
        upd2(M, x, y1, mul, -mul * (y1 - 1));
        upd2(M, x, y2 + 1, -mul, mul * y2);
        upd2(A, x, y1, add, -add * (y1 - 1));
        upd2(A, x, y2 + 1, -add, add * y2);
    }

    void upd(int x1, int y1, int x2, int y2, long long val) {
        upd1(x1, y1, y2, val, -val * (x1 - 1));
        upd1(x2 + 1, y1, y2, -val, val * x2);
    }

    long long query2(long long t[N][N][2], int x, int y) {
        long long mul = 0, add = 0;
        for (int i = y; i > 0; i -= i & -i) {
            mul += t[x][i][0];
            add += t[x][i][1];
        }
        return mul * y + add;
    }

    long long query1(int x, int y) {
        long long mul = 0, add = 0;
        for (int i = x; i > 0; i -= i & -i) {
            mul += query2(M, i, y);
            add += query2(A, i, y);
        }
        return mul * x + add;
    }

    long long query(int x1, int y1, int x2, int y2) {
        return query1(x2, y2) - query1(x1 - 1, y2) - query1(x2, y1 - 1) + query1(x1 - 1, y1 - 1);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int n, m, q;
    cin >> n >> m >> q;

    Fenwick2D ft2d;

    while (q--) {
        int type;
        cin >> type;

        if (type == 1) {
            int x1, y1, x2, y2;
            long long v;
            cin >> x1 >> y1 >> x2 >> y2 >> v;
            ft2d.upd(x1, y1, x2, y2, v);
        } else {
            int x1, y1, x2, y2;
            cin >> x1 >> y1 >> x2 >> y2;
            cout << ft2d.query(x1, y1, x2, y2) << "\n";
        }
    }

    return 0;
}