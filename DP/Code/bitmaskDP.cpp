#include <bits/stdc++.h>
using namespace std;

const int INF = 0x3f3f3f3f;

void tsp(){
    // dp[mask][i] = min cost to visit exactly the cities in mask,
    //               ending at city i
    
    int n;
    cin >> n;
    int dist[20][20];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> dist[i][j];

    int dp[1 << 20][20];

    memset(dp, 0x3f, sizeof(dp)); // fill with INF
    dp[1][0] = 0; // start at city 0, only city 0 visited

    for (int mask = 1; mask < (1 << n); mask++) {
        for (int u = 0; u < n; u++) {
            if (!(mask & (1 << u))) continue; // u must be in mask
            if (dp[mask][u] >= INF) continue;
            
            for (int v = 0; v < n; v++) {
                if (mask & (1 << v)) continue; // v not yet visited
                int new_mask = mask | (1 << v);
                dp[new_mask][v] = min(dp[new_mask][v], 
                                    dp[mask][u] + dist[u][v]);
            }
        }
    }

    // Answer: min over all i of dp[(1<<n)-1][i] + dist[i][0]
    int ans = INF;
    int full = (1 << n) - 1;
    for (int i = 0; i < n; i++)
        ans = min(ans, dp[full][i] + dist[i][0]);
    cout << ans << "\n";
}

void assignment(){
    // dp[mask] = min cost to assign tasks in mask to the first
    //            popcount(mask) people
    int n;
    cin >> n;
    vector<int> dp(1 << n, INF);
    int cost[20][20];
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> cost[i][j];

    dp[0] = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        if (dp[mask] >= INF) continue;
        int person = __builtin_popcount(mask); // which person is next
        if (person >= n) continue;
        
        for (int task = 0; task < n; task++) {
            if (mask & (1 << task)) continue; // task already assigned
            dp[mask | (1 << task)] = min(dp[mask | (1 << task)],
                                        dp[mask] + cost[person][task]);
        }
    }
    // Answer: dp[(1<<n) - 1]
    cout << dp[(1 << n) - 1] << "\n";
}

void sosdp(){
    // f[mask] = sum of a[sub] for all sub ⊆ mask
    int n;
    cin >> n;
    vector<long long> a(1 << n), f(1 << n);
    for (int i = 0; i < (1 << n); i++){
        cin >> a[i];
        f[i] = a[i];
    }

    for (int bit = 0; bit < n; bit++) {
        for (int mask = 0; mask < (1 << n); mask++) {
            if (mask & (1 << bit)) {
                f[mask] += f[mask ^ (1 << bit)];
            }
        }
    }

    // f[mask] now holds sum of a[sub] for all sub ⊆ mask
    for (int i = 0; i < (1 << n); i++)
        cout << f[i] << " \n"[i == (1 << n) - 1];
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    // Call whichever you need:
    // tsp();
    // assignment();
    // sosdp();
    return 0;
}