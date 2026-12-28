/*
Problem

You have $n$ boxes ($n \leq 20$). Box $i$ has $f_i$ identical flowers ($f_i \leq 10^{12}$). Pick exactly $s$ flowers total ($s \leq 10^{14}$). Count the number of distinct selections mod $10^9 + 7$.

In other words: count solutions to

$$x_1 + x_2 + \dots + x_n = s, \quad 0 \leq x_i \leq f_i$$
Step 1: The Generating Functions View

Each box $i$ contributes a polynomial — the choices for how many flowers to pick from it:

$$G_i(x) = 1 + x + x^2 + \dots + x^{f_i} = \frac{1 - x^{f_i + 1}}{1 - x}$$

The answer is the coefficient of $x^s$ in the product:

$$\prod_{i=1}^{n} G_i(x) = \prod_{i=1}^{n} \frac{1 - x^{f_i+1}}{1-x} = \frac{\prod_{i=1}^{n}(1 - x^{f_i+1})}{(1-x)^n}$$
Step 2: What is $(1-x)^{-n}$?

The key identity:

$$\frac{1}{(1-x)^n} = \sum_{s=0}^{\infty} \binom{s+n-1}{n-1} x^s$$

So the coefficient of $x^s$ in $(1-x)^{-n}$ is just stars and bars: $\binom{s+n-1}{n-1}$.

This is the unrestricted count — picking $s$ items from $n$ bins with no upper limits.

Step 3: Expand the Numerator

Now expand $\prod_{i=1}^{n}(1 - x^{f_i+1})$.

Each factor is either $1$ or $-x^{f_i+1}$. So expanding gives $2^n$ terms, one per subset $S \subseteq \{1,\dots,n\}$:

$$\prod_{i=1}^{n}(1 - x^{f_i+1}) = \sum_{S \subseteq \{1,\dots,n\}} (-1)^{|S|} \cdot x^{\sum_{i \in S}(f_i+1)}$$
Step 4: Combine

The answer (coefficient of $x^s$) is:

$$\text{answer} = \sum_{S \subseteq \{1,\dots,n\}} (-1)^{|S|} \cdot \binom{s - \sum_{i \in S}(f_i+1) + n - 1}{n-1}$$

where the binomial is 0 if $s - \sum_{i \in S}(f_i + 1) < 0$.

This is exactly Inclusion-Exclusion on Stars and Bars!

$S = \emptyset$: the unrestricted count $\binom{s+n-1}{n-1}$
$|S| = 1$: subtract cases where one box exceeds its limit
$|S| = 2$: add back cases where two boxes exceed
...
Step 5: The Catch — Giant Numbers

$s$ can be $10^{14}$ and $n \leq 20$. So we need $\binom{s'+n-1}{n-1}$ where $s'$ is huge but $n-1 \leq 19$.

$$\binom{s'+n-1}{n-1} = \frac{(s'+n-1)(s'+n-2)\dots(s'+1)}{(n-1)!}$$

This is a product of only $n-1 \leq 19$ terms! Compute it directly:
*/

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1e9 + 7;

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

long long inv_fact_arr[25];

void precompute() {
    long long f = 1;
    for (int i = 1; i <= 20; i++) f = f * i % MOD;
    inv_fact_arr[20] = power(f, MOD - 2, MOD);
    for (int i = 19; i >= 0; i--) {
        inv_fact_arr[i] = inv_fact_arr[i + 1] * (i + 1) % MOD;
    }
}

long long bigCr(long long big, int r) {
    if (big < r || r < 0) return 0;
    if (r == 0) return 1;
    long long num = 1;
    for (int i = 0; i < r; i++) {
        num = num % MOD * ((big - i) % MOD + MOD) % MOD;
    }
    return num % MOD * inv_fact_arr[r] % MOD;
}

int main() {
    precompute();
    
    int n;
    long long s;
    cin >> n >> s;
    
    vector<long long> f(n);
    for (int i = 0; i < n; i++) cin >> f[i];
    
    long long ans = 0;
    
    for (int mask = 0; mask < (1 << n); mask++) {
        int bits = __builtin_popcount(mask);
        long long excess = 0;
        bool overflow = false;
        
        for (int i = 0; i < n; i++) {
            if (mask & (1 << i)) {
                excess += f[i] + 1;
                if (excess > s) { overflow = true; break; }
            }
        }
        
        if (overflow) continue;
        
        long long remaining = s - excess;
        long long ways = bigCr(remaining + n - 1, n - 1);
        
        if (bits % 2 == 0)
            ans = (ans + ways) % MOD;
        else
            ans = (ans - ways + MOD) % MOD;
    }
    
    cout << ans << endl;
    return 0;
}