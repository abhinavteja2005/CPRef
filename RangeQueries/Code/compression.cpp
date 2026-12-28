#include <bits/stdc++.h>
using namespace std;

// ---- Coordinate Compression Utility ----

// Given an array, returns the compressed version
// and the sorted unique values (for reverse mapping if needed)

struct CoordCompress {
    vector<int> sorted_vals;

    // Call once with ALL values you'll ever query
    void build(vector<int>& vals) {
        sorted_vals = vals;
        sort(sorted_vals.begin(), sorted_vals.end());
        sorted_vals.erase(
            unique(sorted_vals.begin(), sorted_vals.end()),
            sorted_vals.end()
        );
    }

    // Get compressed index (0-indexed)
    int compress(int x) {
        return lower_bound(sorted_vals.begin(), sorted_vals.end(), x)
               - sorted_vals.begin();
    }

    // Get compressed index (1-indexed, for Fenwick Tree)
    int compress1(int x) {
        return compress(x) + 1;
    }

    // Reverse: get original value from compressed index
    int decompress(int idx) {
        return sorted_vals[idx];
    }

    // How many distinct values
    int size() {
        return sorted_vals.size();
    }
};

// ---- Example: Count Inversions using BIT + Coord Compression ----
// An inversion is a pair (i, j) where i < j but a[i] > a[j]

int bit[200005];
int bit_n;

void bit_update(int i, int delta) {
    for (; i <= bit_n; i += i & (-i))
        bit[i] += delta;
}

int bit_query(int i) {
    int sum = 0;
    for (; i > 0; i -= i & (-i))
        sum += bit[i];
    return sum;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    // Step 1: Coordinate compress
    CoordCompress cc;
    cc.build(a);
    bit_n = cc.size(); // BIT size = number of distinct values

    // Step 2: Process from left to right
    // For each element, count how many elements already inserted
    // are GREATER than current element → those form inversions
    long long inversions = 0;
    memset(bit, 0, sizeof(bit));

    for (int i = 0; i < n; i++) {
        int c = cc.compress1(a[i]); // 1-indexed for BIT

        // Elements already in BIT with value > a[i]
        // = total inserted so far - count of elements ≤ a[i]
        int total_so_far = i; // we've inserted i elements before this
        int leq = bit_query(c); // count of elements ≤ c
        inversions += total_so_far - leq;

        // Insert current element
        bit_update(c, 1);
    }

    cout << inversions << "\n";
    return 0;
}