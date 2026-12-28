#include <bits/stdc++.h>
using namespace std;

struct MergeSortTree {
    int n;
    vector<vector<int>> tree;

    MergeSortTree() {}
    MergeSortTree(int n) : n(n), tree(4 * n) {}

    void build(vector<int>& a, int node, int start, int end) {
        if (start == end) {
            tree[node] = {a[start]};
            return;
        }
        int mid = (start + end) / 2;
        build(a, 2 * node, start, mid);
        build(a, 2 * node + 1, mid + 1, end);

        // Merge two sorted children
        merge(
            tree[2 * node].begin(), tree[2 * node].end(),
            tree[2 * node + 1].begin(), tree[2 * node + 1].end(),
            back_inserter(tree[node])
        );
    }

    void build(vector<int>& a) {
        build(a, 1, 1, n);
    }

    // Count of elements ≤ x in range [l, r]
    int query_leq(int l, int r, int x, int node, int start, int end) {
        if (r < start || end < l) return 0;        // completely outside
        if (l <= start && end <= r) {               // completely inside
            // Count elements ≤ x using binary search
            return upper_bound(tree[node].begin(), tree[node].end(), x)
                 - tree[node].begin();
        }
        int mid = (start + end) / 2;
        return query_leq(l, r, x, 2 * node, start, mid)
             + query_leq(l, r, x, 2 * node + 1, mid + 1, end);
    }

    int query_leq(int l, int r, int x) {
        return query_leq(l, r, x, 1, 1, n);
    }

    // Count of elements ≥ x in range [l, r]
    int query_geq(int l, int r, int x) {
        return (r - l + 1) - query_leq(l, r, x - 1);
    }

    // Count of elements in range [lo, hi] within [l, r]
    int query_range(int l, int r, int lo, int hi) {
        return query_leq(l, r, hi) - query_leq(l, r, lo - 1);
    }

    // Kth smallest in [l, r] — binary search on the answer
    // Requires knowing the global min and max, or coordinate compressed values
    int query_kth(int l, int r, int k, vector<int>& sorted_vals) {
        int lo = 0, hi = (int)sorted_vals.size() - 1, ans = 0;
        while (lo <= hi) {
            int mid = (lo + hi) / 2;
            if (query_leq(l, r, sorted_vals[mid]) >= k) {
                ans = sorted_vals[mid];
                hi = mid - 1;
            } else {
                lo = mid + 1;
            }
        }
        return ans;
    }
};

// ============================================
// Demo: count of elements ≤ x in [l, r]
// ============================================

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1); // 1-indexed
    for (int i = 1; i <= n; i++) cin >> a[i];

    MergeSortTree mst(n);
    mst.build(a);

    while (q--) {
        int l, r, x;
        cin >> l >> r >> x;
        cout << mst.query_leq(l, r, x) << "\n";
    }

    return 0;
}