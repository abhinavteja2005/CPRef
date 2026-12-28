#include <bits/stdc++.h>
using namespace std;
#define int long long

const int MOD = 1e9 + 7;  // or 998244353

// ===================== MODULAR ARITHMETIC =====================

// Fix negative mod, bring x into [0, MOD)
int norm(int a) { a %= MOD; if (a < 0) a += MOD; return a; }
int add(int a, int b) { a += b; if (a >= MOD) a -= MOD; return a; }
int sub(int a, int b) { a -= b; if (a < 0) a += MOD; return a; }
int mul(int a, int b) { return (__int128)a * b % MOD; }

// a^b mod m, O(log b)
int power(int a, int b, int m = MOD) {
    int r = 1 % m; a %= m; if (a < 0) a += m;
    while (b > 0) {
        if (b & 1) r = (__int128)r * a % m;
        a = (__int128)a * a % m;
        b >>= 1;
    }
    return r;
}

// Modular inverse (prime mod, Fermat). Requires a % MOD != 0.
int inv(int a) { return power(a, MOD - 2); }

// a / b mod p
int mdiv(int a, int b) { return mul(a, inv(b)); }

// Extended GCD: finds x, y with a*x + b*y = gcd(a,b)
int extgcd(int a, int b, int &x, int &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    int x1, y1, g = extgcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}

// Inverse for ANY mod m; returns -1 if gcd(a,m) != 1
int inv_general(int a, int m) {
    int x, y; a = (a % m + m) % m;
    if (extgcd(a, m, x, y) != 1) return -1;
    return (x % m + m) % m;
}

// All inverses 1..n in O(n), prime mod
vector<int> inverses(int n) {
    vector<int> iv(n + 1, 1);
    for (int i = 2; i <= n; i++) iv[i] = (MOD - MOD / i) * iv[MOD % i] % MOD;
    return iv;
}

// a^(b^c) mod p, p prime. Reduces exponent mod (p-1) via Fermat.
int tower(int a, int b, int c) {
    if (a % MOD == 0) return (b == 0 && c > 0) ? 1 : 0;
    return power(a, power(b, c, MOD - 1));
}

// ===================== nCr (COMBINATORICS) =====================

const int MAXN = 2e6 + 5;  // adjust as needed
int fac[MAXN], ifac[MAXN];

// Call once before using nCr. Precomputes factorials & inverse factorials.
void precompute_nCr() {
    fac[0] = 1;
    for (int i = 1; i < MAXN; i++) fac[i] = mul(fac[i - 1], i);
    ifac[MAXN - 1] = inv(fac[MAXN - 1]);
    for (int i = MAXN - 2; i >= 0; i--) ifac[i] = mul(ifac[i + 1], i + 1);
}

// C(n, r) mod p. Returns 0 if r < 0 or r > n.
int nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return mul(fac[n], mul(ifac[r], ifac[n - r]));
}

// P(n, r) = n! / (n-r)! mod p
int nPr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return mul(fac[n], ifac[n - r]);
}

// Catalan number C(n) = C(2n,n) / (n+1)
int catalan(int n) { return mul(nCr(2 * n, n), inv(n + 1)); }

// Stars and bars: ways to put n identical items into k bins (each >= 0)
int stars_bars(int n, int k) { return nCr(n + k - 1, k - 1); }

// Derangements D(n): permutations with no fixed point. O(n).
int derangement(int n) {
    if (n == 0) return 1; if (n == 1) return 0;
    int a = 1, b = 0;  // D(0)=1, D(1)=0
    for (int i = 2; i <= n; i++) { int c = mul(i - 1, add(a, b)); a = b; b = c; }
    return b;
}

// Lucas theorem: nCr mod small prime p, when n can be huge
int nCr_lucas(int n, int r, int p) {
    if (r == 0) return 1;
    return mul(nCr_lucas(n / p, r / p, p), nCr(n % p, r % p));
    // ^^^ needs fac/ifac precomputed up to p (call precompute_nCr with MAXN >= p)
}

// ===================== SIEVE OF ERATOSTHENES =====================

const int SIEVE_N = 1e6 + 1;
bool is_prime_arr[SIEVE_N];
vector<int> primes;

// Standard sieve. Fills is_prime_arr[] and primes[]. O(N log log N).
void sieve() {
    fill(is_prime_arr, is_prime_arr + SIEVE_N, true);
    is_prime_arr[0] = is_prime_arr[1] = false;
    for (int i = 2; i < SIEVE_N; i++) {
        if (is_prime_arr[i]) {
            primes.push_back(i);
            for (int j = i * i; j < SIEVE_N; j += i) is_prime_arr[j] = false;
        }
    }
}

// ===================== SMALLEST PRIME FACTOR SIEVE =====================

int spf[SIEVE_N];  // smallest prime factor of i

// O(N log log N). After this, factorize any n <= SIEVE_N-1 in O(log n).
void sieve_spf() {
    iota(spf, spf + SIEVE_N, (int)0);
    for (int i = 2; (int)(i * i) < SIEVE_N; i++)
        if (spf[i] == i)
            for (int j = i * i; j < SIEVE_N; j += i)
                if (spf[j] == j) spf[j] = i;
}

// Factorize n using SPF sieve. O(log n). Requires n < SIEVE_N.
// Returns sorted list of {prime, exponent}.
vector<pair<int,int>> factorize_fast(int n) {
    vector<pair<int,int>> res;
    while (n > 1) {
        int p = spf[n], e = 0;
        while (n % p == 0) { n /= p; e++; }
        res.push_back({p, e});
    }
    return res;
}

// ===================== FACTORIZATION (no sieve, any n) =====================

// Trial division. O(sqrt(n)). Works for any n.
// Returns sorted list of {prime, exponent}.
vector<pair<int,int>> factorize(int n) {
    vector<pair<int,int>> res;
    for (int p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            int e = 0;
            while (n % p == 0) { n /= p; e++; }
            res.push_back({p, e});
        }
    }
    if (n > 1) res.push_back({n, 1});
    return res;
}

// Just the distinct prime factors (no exponents). O(sqrt(n)).
vector<int> prime_factors(int n) {
    vector<int> res;
    for (int p = 2; p * p <= n; p++) {
        if (n % p == 0) { res.push_back(p); while (n % p == 0) n /= p; }
    }
    if (n > 1) res.push_back(n);
    return res;
}

// All divisors of n (unsorted). O(sqrt(n)).
vector<int> divisors(int n) {
    vector<int> res;
    for (int i = 1; i * i <= n; i++) {
        if (n % i == 0) { res.push_back(i); if (i != n / i) res.push_back(n / i); }
    }
    return res;
}

// Count of divisors from factorization. O(sqrt(n)).
int count_divisors(int n) {
    int cnt = 1;
    for (int p = 2; p * p <= n; p++) {
        int e = 0;
        while (n % p == 0) { n /= p; e++; }
        cnt *= (e + 1);
    }
    if (n > 1) cnt *= 2;
    return cnt;
}

// Sum of divisors from factorization. O(sqrt(n)).
int sum_divisors(int n) {
    int s = 1;
    for (int p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            int pw = 1;
            while (n % p == 0) { n /= p; pw *= p; }
            s *= (pw * p - 1) / (p - 1);  // (p^(e+1) - 1) / (p - 1)
        }
    }
    if (n > 1) s *= (n + 1);
    return s;
}

// ===================== EULER'S TOTIENT =====================

// Single value phi(n). O(sqrt(n)).
// Counts integers in [1,n] coprime to n.
int phi(int n) {
    int res = n;
    for (int p = 2; p * p <= n; p++) {
        if (n % p == 0) {
            while (n % p == 0) n /= p;
            res -= res / p;  // res *= (1 - 1/p)
        }
    }
    if (n > 1) res -= res / n;
    return res;
}

// Totient sieve: phi[i] for all i in [0, N). O(N log log N).
int phi_arr[SIEVE_N];
void sieve_phi() {
    iota(phi_arr, phi_arr + SIEVE_N, (int)0);
    for (int i = 2; i < SIEVE_N; i++) {
        if (phi_arr[i] == i) {  // i is prime
            for (int j = i; j < SIEVE_N; j += i)
                phi_arr[j] -= phi_arr[j] / i;
        }
    }
}

// ===================== PRIMALITY TEST =====================

// Deterministic Miller-Rabin for n < 3.2e18. O(log^2 n).
bool is_prime(int n) {
    if (n < 2) return false;
    if (n < 4) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;
    int d = n - 1, r = 0;
    while (d % 2 == 0) { d /= 2; r++; }
    for (int a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (a >= n) continue;
        int x = power(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool ok = false;
        for (int i = 0; i < r - 1; i++) { x = (__int128)x * x % n; if (x == n - 1) { ok = true; break; } }
        if (!ok) return false;
    }
    return true;
}

// ===================== GCD / LCM =====================

// gcd and lcm (C++17 has __gcd, but explicit is safer with #define int long long)
int gcd(int a, int b) { while (b) { a %= b; swap(a, b); } return a; }
int lcm(int a, int b) { return a / gcd(a, b) * b; }  // divide first to avoid overflow

// ===================== MOBIUS FUNCTION =====================

int mu[SIEVE_N];  // mu[1]=1, mu[n]=0 if n has squared factor, else (-1)^k where k = #prime factors

void sieve_mobius() {
    fill(mu, mu + SIEVE_N, 0);
    mu[1] = 1;
    vector<int> pr;
    vector<bool> vis(SIEVE_N, false);
    for (int i = 2; i < SIEVE_N; i++) {
        if (!vis[i]) { pr.push_back(i); mu[i] = -1; }
        for (int p : pr) {
            if (i * p >= SIEVE_N) break;
            vis[i * p] = true;
            if (i % p == 0) { mu[i * p] = 0; break; }
            mu[i * p] = -mu[i];
        }
    }
}

signed main() {
    ios::sync_with_stdio(false); cin.tie(0);
    precompute_nCr();
    // sieve();         // uncomment if needed
    // sieve_spf();     // uncomment if needed
    // sieve_phi();     // uncomment if needed
    // sieve_mobius();   // uncomment if needed
}