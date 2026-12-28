#include <bits/stdc++.h>
using namespace std;

// ============================================
// Segment Tree — Point Update + Range Query
// ============================================

struct SegTree {
    int n;
    vector<long long> tree;

    // Identity element: 0 for sum, LLONG_MAX for min, LLONG_MIN for max
    static const long long IDENTITY = 0;

    // Combine two values — change this for different operations
    long long combine(long long a, long long b) {
        return a + b;  // sum
        // return min(a, b);  // range min
        // return max(a, b);  // range max
        // return __gcd(a, b); // range GCD
    }

    SegTree() {}
    SegTree(int n) : n(n), tree(4 * n, IDENTITY) {}

    // Build from array (1-indexed input)
    void build(vector<long long>& a, int node, int start, int end) {
        if (start == end) {
            tree[node] = a[start];
            return;
        }
        int mid = (start + end) / 2;
        build(a, 2 * node, start, mid);
        build(a, 2 * node + 1, mid + 1, end);
        tree[node] = combine(tree[2 * node], tree[2 * node + 1]);
    }

    void build(vector<long long>& a) {
        build(a, 1, 1, n);
    }

    // Point update: set a[idx] += val (or a[idx] = val for assignment)
    void update(int idx, long long val, int node, int start, int end) {
        if (start == end) {
            tree[node] += val;    // point add
            // tree[node] = val;  // point set
            return;
        }
        int mid = (start + end) / 2;
        if (idx <= mid)
            update(idx, val, 2 * node, start, mid);
        else
            update(idx, val, 2 * node + 1, mid + 1, end);
        tree[node] = combine(tree[2 * node], tree[2 * node + 1]);
    }

    void update(int idx, long long val) {
        update(idx, val, 1, 1, n);
    }

    // Range query: combine all values in [l..r]
    long long query(int l, int r, int node, int start, int end) {
        if (r < start || end < l)       // completely outside
            return IDENTITY;
        if (l <= start && end <= r)      // completely inside
            return tree[node];
        int mid = (start + end) / 2;
        return combine(
            query(l, r, 2 * node, start, mid),
            query(l, r, 2 * node + 1, mid + 1, end)
        );
    }

    long long query(int l, int r) {
        return query(l, r, 1, 1, n);
    }
};

/*
Switching Operations — Just Change Two Things

To go from range sum to range min:

cpp
// Change 1: Identity
static const long long IDENTITY = LLONG_MAX;  // was 0

// Change 2: Combine
long long combine(long long a, long long b) {
    return min(a, b);  // was a + b
}

That's it. Everything else stays the same. This is why segment tree is powerful — the structure is generic.

Operation	Identity	Combine
Sum	0	a + b
Min	LLONG_MAX	min(a, b)
Max	LLONG_MIN	max(a, b)
GCD	0	__gcd(a, b)
Bitwise OR	0	a | b
Bitwise AND	~0LL	a & b
Product	1	a * b
*/

/*
Key Gotchas for Contest
Array size 4*n — not 2*n. The recursive tree can use up to 4n nodes. Allocate 4*n to be safe.
1-indexed vs 0-indexed — recursive version is typically 1-indexed, iterative is 0-indexed. Don't mix them up.
Identity element must be correct — wrong identity = wrong answers on partial overlaps. 0 for sum, INF for min, -INF for max.
Build first, then query — if you skip build and just do updates, the internal nodes won't be initialized properly (unless you initialized tree to identity, which is fine for sum=0).
Segment tree on values vs indices — sometimes you build a segment tree over values (after coordinate compression), not over array indices. Know which you're doing.
*/

struct IterSegTree { // this is 0-indexed!!
    int n;
    vector<long long> tree;

    IterSegTree(int n) : n(n), tree(2 * n, 0) {}

    // Build from array (0-indexed input)
    void build(vector<long long>& a) {
        for (int i = 0; i < n; i++)
            tree[n + i] = a[i];
        for (int i = n - 1; i >= 1; i--)
            tree[i] = tree[2*i] + tree[2*i+1]; // combine
    }

    // Point update: add val to position i (0-indexed)
    void update(int i, long long val) {
        i += n;
        tree[i] += val;
        for (i /= 2; i >= 1; i /= 2)
            tree[i] = tree[2*i] + tree[2*i+1]; // combine
    }

    // Range query [l, r) — half-open, 0-indexed
    long long query(int l, int r) {
        long long res = 0; // identity
        for (l += n, r += n; l < r; l /= 2, r /= 2) {
            if (l & 1) res += tree[l++];   // combine
            if (r & 1) res += tree[--r];   // combine
        }
        return res;
    }
};

// ============================================
// Demo
// ============================================

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> a(n + 1); // 1-indexed
    for (int i = 1; i <= n; i++) cin >> a[i];

    SegTree seg(n);
    seg.build(a);

    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int idx; long long val;
            cin >> idx >> val;
            seg.update(idx, val); // add val to position idx
        } else {
            int l, r;
            cin >> l >> r;
            cout << seg.query(l, r) << "\n";
        }
    }

    return 0;
}

