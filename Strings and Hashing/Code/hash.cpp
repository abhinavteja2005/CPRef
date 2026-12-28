#include <bits/stdc++.h>
using namespace std;

struct StringHash {
    // Double hash to avoid collisions
    static const long long MOD1 = 1e9 + 7, MOD2 = 1e9 + 9;
    static const long long BASE1 = 31, BASE2 = 37;

    int n;
    vector<long long> h1, h2, pw1, pw2;

    StringHash() {}

    StringHash(const string& s) {
        n = s.size();
        h1.resize(n + 1, 0);
        h2.resize(n + 1, 0);
        pw1.resize(n + 1, 1);
        pw2.resize(n + 1, 1);

        // Precompute powers
        for (int i = 1; i <= n; i++) {
            pw1[i] = pw1[i-1] * BASE1 % MOD1;
            pw2[i] = pw2[i-1] * BASE2 % MOD2;
        }

        // Precompute prefix hashes
        for (int i = 0; i < n; i++) {
            int c = s[i] - 'a' + 1;  // map 'a'->1, 'b'->2, ... NEVER map to 0
            h1[i+1] = (h1[i] * BASE1 + c) % MOD1;
            h2[i+1] = (h2[i] * BASE2 + c) % MOD2;
        }
    }

    // Get hash of substring s[l..r] (0-indexed, inclusive)
    pair<long long, long long> get(int l, int r) {
        int len = r - l + 1;
        long long hash1 = (h1[r+1] - h1[l] * pw1[len] % MOD1 + MOD1 * 2) % MOD1;
        long long hash2 = (h2[r+1] - h2[l] * pw2[len] % MOD2 + MOD2 * 2) % MOD2;
        return {hash1, hash2};
    }

    // Check if s[l1..r1] == s[l2..r2]
    bool equal(int l1, int r1, int l2, int r2) {
        return get(l1, r1) == get(l2, r2);
    }
};

// ============================================
// Example 1: Find all occurrences of pattern in text
// ============================================

void find_pattern(const string& text, const string& pattern) {
    int n = text.size(), m = pattern.size();
    if (m > n) return;

    StringHash ht(text);
    StringHash hp(pattern);

    auto pat_hash = hp.get(0, m - 1);

    for (int i = 0; i + m - 1 < n; i++) {
        if (ht.get(i, i + m - 1) == pat_hash) {
            cout << "Found at index " << i << "\n";
            // Optional: verify with actual string comparison to be 100% safe
        }
    }
}

// ============================================
// Example 2: Longest Common Prefix of two suffixes
// ============================================

int longest_common_prefix(StringHash& sh, int i, int j) {
    int lo = 0, hi = min(sh.n - i, sh.n - j);
    int ans = 0;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (sh.get(i, i + mid - 1) == sh.get(j, j + mid - 1)) {
            ans = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return ans;
}

// ============================================
// Example 3: Count distinct substrings
// ============================================

long long count_distinct_substrings(const string& s) {
    int n = s.size();
    StringHash sh(s);
    set<pair<long long,long long>> seen;

    for (int len = 1; len <= n; len++) {
        for (int i = 0; i + len - 1 < n; i++) {
            seen.insert(sh.get(i, i + len - 1));
        }
    }
    return seen.size();
    // Note: this is O(n²) — for O(n log n), use suffix array
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string text, pattern;
    cin >> text >> pattern;

    find_pattern(text, pattern);

    return 0;
}