#include <bits/stdc++.h>
using namespace std;

struct LazySegTree {
    int n;
    vector<long long> tree, lazy;

    LazySegTree() {}
    LazySegTree(int n) : n(n), tree(4 * n, 0), lazy(4 * n, 0) {}

    // Push lazy tag from node to its children
    void pushdown(int node, int start, int end) {
        if (lazy[node] != 0) {
            int mid = (start + end) / 2;
            apply(2 * node, start, mid, lazy[node]);
            apply(2 * node + 1, mid + 1, end, lazy[node]);
            lazy[node] = 0;
        }
    }

    // Apply a lazy value to a node
    void apply(int node, int start, int end, long long val) {
        tree[node] += val * (end - start + 1);  // sum: add val to each of (end-start+1) elements
        lazy[node] += val;                       // accumulate for children
    }

    void build(vector<long long>& a, int node, int start, int end) {
        if (start == end) {
            tree[node] = a[start];
            return;
        }
        int mid = (start + end) / 2;
        build(a, 2 * node, start, mid);
        build(a, 2 * node + 1, mid + 1, end);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    void build(vector<long long>& a) {
        build(a, 1, 1, n);
    }

    // Range update: add val to every element in [l..r]
    void update(int l, int r, long long val, int node, int start, int end) {
        if (r < start || end < l) return;          // completely outside
        if (l <= start && end <= r) {               // completely inside
            apply(node, start, end, val);
            return;
        }
        pushdown(node, start, end);                 // MUST push before going deeper
        int mid = (start + end) / 2;
        update(l, r, val, 2 * node, start, mid);
        update(l, r, val, 2 * node + 1, mid + 1, end);
        tree[node] = tree[2 * node] + tree[2 * node + 1];
    }

    void update(int l, int r, long long val) {
        update(l, r, val, 1, 1, n);
    }

    // Range query: sum of [l..r]
    long long query(int l, int r, int node, int start, int end) {
        if (r < start || end < l) return 0;         // completely outside
        if (l <= start && end <= r) return tree[node]; // completely inside
        pushdown(node, start, end);                  // MUST push before going deeper
        int mid = (start + end) / 2;
        return query(l, r, 2 * node, start, mid)
             + query(l, r, 2 * node + 1, mid + 1, end);
    }

    long long query(int l, int r) {
        return query(l, r, 1, 1, n);
    }
};

/*
Sometimes instead of "add 5 to range", you need "set everything in range to 5". The lazy logic changes:

cpp
// apply changes to:
void apply(int node, int start, int end, long long val) {
    tree[node] = val * (end - start + 1);  // overwrite, not add
    lazy[node] = val;
}

// pushdown: same structure, but need a sentinel to know if lazy is "active"
// Use lazy[node] = LLONG_MIN (or a bool flag) to mean "no pending set"

void pushdown(int node, int start, int end) {
    if (lazy[node] != NO_LAZY) {   // NO_LAZY = some sentinel like LLONG_MIN
        int mid = (start + end) / 2;
        apply(2 * node, start, mid, lazy[node]);
        apply(2 * node + 1, mid + 1, end, lazy[node]);
        lazy[node] = NO_LAZY;
    }
}
*/

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    LazySegTree seg(n);
    seg.build(a);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r;
            long long val;
            cin >> l >> r >> val;
            seg.update(l, r, val);
        } else {
            int l, r;
            cin >> l >> r;
            cout << seg.query(l, r) << "\n";
        }
    }

    return 0;
}