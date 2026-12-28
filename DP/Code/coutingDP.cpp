#include <bits/stdc++.h>
using namespace std;

const int MOD = 1e9 + 7;
const int MAXN = 1e6 + 5;

// Modular exponentiation (for inverse, nCr, etc.)
long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    base %= mod;
    while (exp > 0) {
        if (exp & 1) result = result * base % mod;
        base = base * base % mod;
        exp >>= 1;
    }
    return result;
}

// Modular inverse (when MOD is prime)
long long inv(long long a) {
    return power(a, MOD - 2, MOD);
}

// Precompute factorials and inverse factorials for nCr
long long fact[MAXN], ifact[MAXN];
void precompute(int n) {
    fact[0] = 1;
    for (int i = 1; i <= n; i++)
        fact[i] = fact[i-1] * i % MOD;
    ifact[n] = inv(fact[n]);
    for (int i = n-1; i >= 0; i--)
        ifact[i] = ifact[i+1] * (i+1) % MOD;
}

long long nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return fact[n] % MOD * ifact[r] % MOD * ifact[n-r] % MOD;
}