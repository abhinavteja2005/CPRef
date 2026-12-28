/*
You are given an infinite integer number line, initially with no obstacles, and $Q$ queries to process in order.
Query Types

* `1 x` — Place an obstacle at integer position $x$.
* `2 x y` — Check whether there is at least one obstacle in the closed range $[x - y,\, x + y]$.
   * Append `'1'` to the answer string if the range contains no obstacles.
   * Append `'0'` to the answer string if the range contains at least one obstacle.

Input Format

* The first line contains an integer $Q$, the number of queries.
* Each of the next $Q$ lines describes a query in one of the two formats above (`1 x` or `2 x y`).

Q < 1e5
-1e9 < x, y < 1e9

Output Format

* Output a single string of `'0'` and `'1'` characters (in order of appearance) corresponding to all Type `2` queries.
*/

#include <bits/stdc++.h>
using namespace std;

struct BIT {
    int n;
    vector<int> tree;
    BIT(int n) : n(n), tree(n + 2, 0) {}
    void update(int i, int delta) {
        for (; i <= n; i += i & (-i))
            tree[i] += delta;
    }
    int query(int i) {
        int s = 0;
        for (; i > 0; i -= i & (-i))
            s += tree[i];
        return s;
    }
    int query(int l, int r) {
        if (l > r) return 0;
        return query(r) - query(l - 1);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int Q;
    cin >> Q;

    vector<array<int,3>> queries(Q);
    vector<int> coords;

    for (int i = 0; i < Q; i++) {
        cin >> queries[i][0];
        if (queries[i][0] == 1) {
            cin >> queries[i][1];
            queries[i][2] = 0;
            coords.push_back(queries[i][1]);
        } else {
            cin >> queries[i][1] >> queries[i][2];
            int x = queries[i][1], y = queries[i][2];
            coords.push_back(x - y);
            coords.push_back(x + y);
            coords.push_back(x); // not strictly needed, but safe
        }
    }

    // Coordinate compression
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());
    auto compress = [&](int v) -> int {
        return lower_bound(coords.begin(), coords.end(), v)
               - coords.begin() + 1; // 1-indexed for BIT
    };

    int sz = coords.size();
    BIT bit(sz);
    string ans;

    for (int i = 0; i < Q; i++) {
        if (queries[i][0] == 1) {
            int cx = compress(queries[i][1]);
            bit.update(cx, 1);
        } else {
            int x = queries[i][1], y = queries[i][2];
            int cl = compress(x - y);
            int cr = compress(x + y);
            int cnt = bit.query(cl, cr);
            ans += (cnt == 0) ? '1' : '0';
        }
    }

    cout << ans << "\n";
    return 0;
}