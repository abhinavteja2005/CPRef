#include <bits/stdc++.h>
using namespace std;

struct BIT2D {
    int n, m;
    vector<vector<long long>> tree;

    BIT2D() {}
    BIT2D(int n, int m) : n(n), m(m), tree(n + 1, vector<long long>(m + 1, 0)) {}

    // Point update: add val to cell (r, c)
    void update(int r, int c, long long val) {
        for (int i = r; i <= n; i += i & (-i))
            for (int j = c; j <= m; j += j & (-j))
                tree[i][j] += val;
    }

    // Prefix query: sum of rectangle (1,1) to (r, c)
    long long query(int r, int c) {
        long long sum = 0;
        for (int i = r; i > 0; i -= i & (-i))
            for (int j = c; j > 0; j -= j & (-j))
                sum += tree[i][j];
        return sum;
    }

    // Subrectangle query: sum of (r1, c1) to (r2, c2)
    long long query(int r1, int c1, int r2, int c2) {
        return query(r2, c2)
             - query(r1 - 1, c2)
             - query(r2, c1 - 1)
             + query(r1 - 1, c1 - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    BIT2D bit(n, m);

    // Build from initial grid
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            long long val;
            cin >> val;
            bit.update(i, j, val);
        }
    }

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            // Point update
            int r, c;
            long long val;
            cin >> r >> c >> val;
            bit.update(r, c, val);
        } else {
            // Subrectangle sum query
            int r1, c1, r2, c2;
            cin >> r1 >> c1 >> r2 >> c2;
            cout << bit.query(r1, c1, r2, c2) << "\n";
        }
    }

    return 0;
}