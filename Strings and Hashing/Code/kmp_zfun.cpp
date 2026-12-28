#include <bits/stdc++.h>
using namespace std;

// ============================================
// KMP — Prefix Function
// ============================================

vector<int> prefix_function(const string& s) {
    int n = s.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; i++) {
        int len = pi[i - 1];
        while (len > 0 && s[i] != s[len])
            len = pi[len - 1];
        if (s[i] == s[len])
            len++;
        pi[i] = len;
    }
    return pi;
}

// Find all occurrences of pattern in text. Returns starting indices (0-indexed).
vector<int> kmp_search(const string& text, const string& pattern) {
    string combined = pattern + "$" + text;
    vector<int> pi = prefix_function(combined);
    int m = pattern.size();
    vector<int> matches;
    for (int i = m + 1; i < (int)combined.size(); i++) {
        if (pi[i] == m) {
            matches.push_back(i - 2 * m); // position in text
        }
    }
    return matches;
}

// ============================================
// Z-function
// ============================================

vector<int> z_function(const string& s) {
    int n = s.size();
    vector<int> z(n, 0);
    int L = 0, R = 0;
    for (int i = 1; i < n; i++) {
        if (i < R)
            z[i] = min(R - i, z[i - L]);
        while (i + z[i] < n && s[z[i]] == s[i + z[i]])
            z[i]++;
        if (i + z[i] > R) {
            L = i;
            R = i + z[i];
        }
    }
    return z;
}

// Find all occurrences of pattern in text. Returns starting indices (0-indexed).
vector<int> z_search(const string& text, const string& pattern) {
    string combined = pattern + "$" + text;
    vector<int> z = z_function(combined);
    int m = pattern.size();
    vector<int> matches;
    for (int i = m + 1; i < (int)combined.size(); i++) {
        if (z[i] == m) {
            matches.push_back(i - m - 1); // position in text
        }
    }
    return matches;
}

// ============================================
// Demo
// ============================================

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string text, pattern;
    cin >> text >> pattern;

    // Using KMP
    vector<int> kmp_matches = kmp_search(text, pattern);
    cout << "KMP found " << kmp_matches.size() << " matches:\n";
    for (int pos : kmp_matches) cout << pos << " ";
    cout << "\n";

    // Using Z-function
    vector<int> z_matches = z_search(text, pattern);
    cout << "Z found " << z_matches.size() << " matches:\n";
    for (int pos : z_matches) cout << pos << " ";
    cout << "\n";

    return 0;
}