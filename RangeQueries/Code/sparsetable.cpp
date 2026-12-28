#include <bits/stdc++.h>
using namespace std;

struct SparseTable {
    int n, K;
    vector<vector<int>> table;
    vector<int> lg;

    SparseTable() {}

    SparseTable(vector<int>& a) {
        n = a.size();
        K = __lg(n) + 1;    // number of levels needed
        table.assign(K, vector<int>(n));
        lg.resize(n + 1);

        // Precompute log
        lg[1] = 0;
        for (int i = 2; i <= n; i++)
            lg[i] = lg[i / 2] + 1;

        // Base case: ranges of length 1
        table[0] = a;

        // Fill table
        for (int k = 1; k < K; k++) {
            for (int i = 0; i + (1 << k) - 1 < n; i++) {
                table[k][i] = min(table[k-1][i], table[k-1][i + (1 << (k-1))]);
                // For max: use max(...)
                // For GCD: use __gcd(...)
            }
        }
    }

    // Query min in [l, r] (0-indexed), O(1)
    int query(int l, int r) {
        int k = lg[r - l + 1];
        return min(table[k][l], table[k][r - (1 << k) + 1]);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n);
    for (int& x : a) cin >> x;

    SparseTable st(a);

    while (q--) {
        int l, r;
        cin >> l >> r;
        l--; r--;  // convert to 0-indexed if input is 1-indexed
        cout << st.query(l, r) << "\n";
    }

    return 0;
}