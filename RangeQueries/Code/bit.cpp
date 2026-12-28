#include <bits/stdc++.h>
using namespace std;

// ============================================
// Fenwick Tree / BIT — 1-indexed
// ============================================

struct BIT {
    int n;
    vector<long long> tree;

    BIT() {}
    BIT(int n) : n(n), tree(n + 1, 0) {}

    // Add delta to position i
    void update(int i, long long delta) {
        for (; i <= n; i += i & (-i))
            tree[i] += delta;
    }

    // Prefix sum [1..i]
    long long query(int i) {
        long long sum = 0;
        for (; i > 0; i -= i & (-i))
            sum += tree[i];
        return sum;
    }

    // Range sum [l..r]
    long long query(int l, int r) {
        return query(r) - query(l - 1);
    }

    // ---- Range update + Point query mode ----
    // Add v to all positions in [l..r]
    void range_update(int l, int r, long long v) {
        update(l, v);
        update(r + 1, -v);
    }

    // Get value at position i (after range updates)
    long long point_query(int i) {
        return query(i);
    }
};

// ============================================
// Demo
// ============================================

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // --- Pattern 1: Point update + Range query ---
    int n, q;
    cin >> n >> q;
    BIT bit(n);

    // Build from initial array
    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        bit.update(i, a[i]);
    }

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            // Point update: add v to position i
            int i; long long v;
            cin >> i >> v;
            bit.update(i, v);
        } else {
            // Range query: sum of [l..r]
            int l, r;
            cin >> l >> r;
            cout << bit.query(l, r) << "\n";
        }
    }

    return 0;
}