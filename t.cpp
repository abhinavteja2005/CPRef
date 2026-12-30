#include <bits/stdc++.h>
using namespace std;

#define int long long
const int MOD = 1e9 + 7; 

int binpow(int a, int b, int m = MOD) {
    int r = 1 % m; a %= m; if (a < 0) a += m;
    while (b > 0) {
        if (b & 1) r = (__int128)r * a % m;
        a = (__int128)a * a % m;
        b >>= 1;
    }
    return r;
}

// mod should be prime
int modinv(int a, int mod = MOD) { return binpow(a, mod - 2); }

int extgcd(int a, int b, int &x, int &y) {
    if (b == 0) { x = 1; y = 0; return a; }
    int x1, y1, g = extgcd(b, a % b, x1, y1);
    x = y1; y = x1 - (a / b) * y1;
    return g;
}

int modinv_general(int a, int m) {
    int x, y; a = (a % m + m) % m;
    if (extgcd(a, m, x, y) != 1) return -1;
    return (x % m + m) % m;
}

vector<int> modinverses(int n) {
    vector<int> iv(n + 1, 1);
    for (int i = 2; i <= n; i++) iv[i] = (MOD - MOD / i) * iv[MOD % i] % MOD;
    return iv;
}

const int facN = 2e6 + 5; 
int fac[facN], ifac[facN];
int mul(int a, int b) { return (__int128)a * b % MOD; }

void precompute_nCr() {
    fac[0] = 1;
    for (int i = 1; i < facN; i++) fac[i] = mul(fac[i - 1], i);
    ifac[facN - 1] = modinv(fac[facN - 1]);
    for (int i = facN - 2; i >= 0; i--) ifac[i] = mul(ifac[i + 1], i + 1);
}

int nCr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return mul(fac[n], mul(ifac[r], ifac[n - r]));
}

int nPr(int n, int r) {
    if (r < 0 || r > n) return 0;
    return mul(fac[n], ifac[n - r]);
}

const int SIEVE_N = 1e6 + 1;
bool isPrime[SIEVE_N];
vector<int> primes;

void sieve() {
    fill(isPrime, isPrime + SIEVE_N, true);
    isPrime[0] = isPrime[1] = false;
    for (int i = 2; i < SIEVE_N; i++) {
        if (isPrime[i]) {
            primes.push_back(i);
            for (int j = i * i; j < SIEVE_N; j += i) isPrime[j] = false;
        }
    }
}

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

vector<int> prime_factors(int n) {
    vector<int> res;
    for (int p = 2; p * p <= n; p++) {
        if (n % p == 0) { res.push_back(p); while (n % p == 0) n /= p; }
    }
    if (n > 1) res.push_back(n);
    return res;
}

vector<int> divisors(int n) {
    vector<int> res;
    for (int i = 1; i * i <= n; i++) {
        if (n % i == 0) { res.push_back(i); if (i != n / i) res.push_back(n / i); }
    }
    return res;
}

bool has_cycle(vector<vector<int>>& graph) {
    int n = graph.size();
    vector<int> color(n, 0);

    auto dfs = [&](auto&& self, int u) -> bool {
        color[u] = 1;
        for (int v : graph[u]) {
            if (color[v] == 1) return true;
            if (color[v] == 0 && self(self, v)) return true;
        }
        color[u] = 2;
        return false;
    };

    for (int i = 0; i < n; i++)
        if (color[i] == 0 && dfs(dfs, i)) return true;
    return false;
}

void solve(){
    
}

signed main(){
    ios::sync_with_stdio(false); 
    cin.tie(0);

    int tt;
    cin >> tt;

    while(tt--){
        solve();
    }
    return 0;
}