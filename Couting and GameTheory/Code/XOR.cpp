#include <bits/stdc++.h>
using namespace std;
#define int long long

// ===================== XOR Binary Trie =====================
// Stores a multiset of integers. Supports insert, erase, and
// max/min XOR queries against any stored value. O(B) per op.
struct Trie {
    static const int B = 60;
    vector<array<int,2>> ch;
    vector<int> cnt;
    Trie() { ch.push_back({0, 0}); cnt.push_back(0); }

    // Insert x into the trie (d=1) or erase one copy (d=-1)
    void add(int x, int d = 1) {
        int u = 0; cnt[u] += d;
        for (int b = B-1; b >= 0; b--) {
            int c = x >> b & 1;
            if (!ch[u][c]) { ch[u][c] = ch.size(); ch.push_back({0,0}); cnt.push_back(0); }
            u = ch[u][c]; cnt[u] += d;
        }
    }
    void erase(int x) { add(x, -1); }

    // Returns max(x ^ y) over all y in the trie. Trie must be non-empty.
    int mx(int x) {
        int u = 0, r = 0;
        for (int b = B-1; b >= 0; b--) {
            int c = x >> b & 1;
            if (ch[u][c^1] && cnt[ch[u][c^1]] > 0) { r |= 1LL << b; u = ch[u][c^1]; }
            else u = ch[u][c];
        }
        return r;
    }

    // Returns min(x ^ y) over all y in the trie. Trie must be non-empty.
    int mn(int x) {
        int u = 0, r = 0;
        for (int b = B-1; b >= 0; b--) {
            int c = x >> b & 1;
            if (ch[u][c] && cnt[ch[u][c]] > 0) u = ch[u][c];
            else { r |= 1LL << b; u = ch[u][c^1]; }
        }
        return r;
    }
};

// ---- Trie-based helpers ----

// Max a[i]^a[j] over all pairs i<j. O(n*B).
int max_pair_xor(const vector<int>& a) {
    Trie t; t.add(a[0]); int ans = 0;
    for (int i = 1; i < (int)a.size(); i++) {
        ans = max(ans, t.mx(a[i]));
        t.add(a[i]);
    }
    return ans;
}

// Min a[i]^a[j] over all pairs i<j. O(n log n), no trie needed.
int min_pair_xor(vector<int> a) {
    sort(a.begin(), a.end()); int ans = LLONG_MAX;
    for (int i = 0; i+1 < (int)a.size(); i++) ans = min(ans, a[i] ^ a[i+1]);
    return ans;
}

// Max XOR of any non-empty contiguous subarray. O(n*B).
// Uses: pre[r]^pre[l-1] = XOR(a[l..r]), so it's max pair on prefix XORs.
int max_subarray_xor(const vector<int>& a) {
    Trie t; t.add(0);
    int p = 0, ans = 0;
    for (int x : a) { p ^= x; ans = max(ans, t.mx(p)); t.add(p); }
    return ans;
}

// Max XOR of any path in a weighted tree. O(n*B).
// Uses: path(u,v) = d[u]^d[v] since root-to-LCA cancels.
// g[u] = {{v, weight}, ...}, 0-indexed, n nodes.
int max_path_xor(int n, vector<vector<pair<int,int>>>& g) {
    vector<int> d(n, 0); vector<bool> vis(n, false);
    queue<int> q; q.push(0); vis[0] = true;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        for (auto [v, w] : g[u]) if (!vis[v]) { vis[v] = true; d[v] = d[u] ^ w; q.push(v); }
    }
    return max_pair_xor(d);
}

// ===================== XOR Basis (Linear Basis) =====================
// Maintains a basis for the XOR vector space of inserted values.
// Supports: max subset XOR, reachability check, counting distinct XORs.
// O(B) per insert/query. At most B=60 basis vectors.
struct Basis {
    int b[60] = {};
    int sz = 0;  // number of basis vectors (rank)

    // Insert x. Returns true if x was linearly independent (expanded the basis).
    // If false, x was already representable by existing basis.
    bool add(int x) {
        for (int i = 59; i >= 0; i--) {
            if (!(x >> i & 1)) continue;
            if (!b[i]) { b[i] = x; sz++; return true; }
            x ^= b[i];
        }
        return false;
    }

    // Max XOR achievable by XOR-ing any subset of inserted values.
    // Pass r=0 for global max, or r=start_value to maximize start^subset.
    int mx(int r = 0) {
        for (int i = 59; i >= 0; i--) r = max(r, r ^ b[i]);
        return r;
    }

    // Can x be formed by XOR-ing some subset of inserted values?
    bool can(int x) {
        for (int i = 59; i >= 0; i--) if (x >> i & 1) { if (!b[i]) return false; x ^= b[i]; }
        return true;
    }

    // Number of distinct XOR values achievable = 1LL << sz
};

// ---- Basis-based helpers ----

// Max XOR of any subset of array elements. O(n*B).
int max_subset_xor(const vector<int>& a) {
    Basis bas;
    for (int x : a) bas.add(x);
    return bas.mx();
}

// CF 1101G: max groups where every group's XOR != 0.
// Build basis from prefix XORs. If total XOR == 0, impossible (-1).
// Otherwise answer = rank of the basis (bas.sz).
// Why: each basis vector lets us "cut" the array at a new point.
int max_nonzero_xor_groups(const vector<int>& a) {
    Basis bas;
    int p = 0;
    for (int x : a) { p ^= x; bas.add(p); }
    if (p == 0) return -1;        // total XOR is 0 → last group always 0
    return bas.sz;                 // rank = max number of groups
}

// Count distinct XOR values achievable from any subset. O(n*B).
int count_distinct_xors(const vector<int>& a) {
    Basis bas;
    for (int x : a) bas.add(x);
    return 1LL << bas.sz;
}