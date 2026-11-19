#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 998244353;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
/*
 * Problem: Moortal Cowmbat
 * Contest: USACO 2019 December - Gold
 * Problem 3
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=971
 *
 * Topics:
 *   - Dynamic Programming (DP)
 *   - Floyd-Warshall (All-Pairs Shortest Paths)
 *   - Prefix Sum
 *   - DP State Optimization / Precomputed Minimum
 *
 * Approach:
 *   1. Apply Floyd-Warshall to compute the minimum
 *      conversion cost between every pair of characters.
 *
 *   2. Precompute prefix[i][j]:
 *      Total cost of converting the first i characters
 *      of the original string into character j.
 *
 *   3. Define dp[i][j]:
 *      Minimum cost to convert the first i characters
 *      into a valid string ending with character j,
 *      where every streak has length at least K.
 *
 *   4. Two DP transitions:
 *
 *      (A) Extend the current streak:
 *          dp[i][j] = dp[i-1][j] + cost[s[i]][j]
 *
 *      (B) Start a new streak of length K:
 *          dp[i][j] = best[i-K]
 *                   + prefix[i][j] - prefix[i-K][j]
 *
 *      Note: s[i] above uses conceptual 1-based indexing.
 *
 *   5. Optimization:
 *      best[i] = min(dp[i][j]) over all characters j.
 *
 *      This reduces the DP complexity from
 *      O(N * M^2) to O(N * M).
 *
 * Base Case:
 *   best[0] = 0
 *   All other DP states are initially INF.
 *
 * Answer:
 *   best[N]
 *
 * Time Complexity:  O(M^3 + N*M)
 * Space Complexity: O(N*M + M^2)
 *
 * Key Pattern:
 *   Shortest Paths + DP on Strings
 *   + Prefix Sum + Precomputed Minimum
 */
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("cowmbat.in", "r", stdin); freopen("cowmbat.out", "w", stdout);
    ll n, m, k; cin >> n >> m >> k;
    string s; cin >> s;
    vector<vector<ll>> cost(m + 1, vector<ll>(m + 1, 0));
    for(ll i = 1; i <= m; i++){
        for(ll j = 1; j <= m; j++)cin >> cost[i][j]; // cost to switch from char i to j
    }
    // Floyd and Warshall to find path with lowest cost of every pair (i, j) (APSP ~ All-Pairs Shortest Path)
    // O M ^ 3
    for(ll k = 1; k <= m; k++){ // k is intermediate node cost[k][i][j] = min(cost[k-1][i][k] + cost [k-1][k][j], cost [k-1][i][j]) (going through k v/s skipping k)
        for(ll i = 1; i <= m; i++){
            for(ll j = 1; j <= m; j++){
                cost[i][j] = min(cost[i][j], cost[i][k] + cost[k][j]);
            }
        }
    }

    // For string s, defining dp[i][j] is the min cost to convert prefix s[1..i] into a valid streak
    // the last streak ends with char j, having length at least k
    vector<vector<ll>>dp(n + 1, vector<ll>(m + 1, INF));
    
    // Two Transitions
    // 1st: continue the old streak dp[i][j] = dp[i-1][j] + cost[s[i]][j]
    // 2nd: create a new streak with length = k -> cost = min(dp[i-k][x]) + sum cost[s[t]][j] from t = i - K + 1 to i (K elements)
    // * min(dp[i-k][x]) means a preifx from 1 -> i - k with a valid streak and lowest cost possible
    // -> querying the sum of the cost from i-K+1 to i -> prefix sum

    // Building prefix
    vector<vector<ll>> prefix(n + 1, vector<ll>(m + 1, 0));
    for(ll i = 1; i <= m; i++){
        for(ll j = 0; j < n; j++){
            prefix[j+1][i] = prefix[j][i] + cost[s[j] - 'a' + 1][i]; // prefix[j][i] means cost to convert all the char from 1 -> j into i
        }
    }

    vector<ll>best(n + 1, INF); // used to stored the min cost of a valid streak at position i ~ representing the min(dp[i-k][x])
    best[0] = 0; // best[0] = 0 as when i = k, we create the first streak. If best[0] = INF, we could never create a valid streak
    for(ll i = 1; i <= n; i++){
        for(ll j = 1; j <= m; j++){
            // Extending current streak
            if(i > 1 && dp[i-1][j] != INF) dp[i][j] = min(dp[i-1][j] + cost[s[i-1] - 'a' + 1][j], dp[i][j]);
            // Start a new streak of length k
            if(i >= k && best[i-k] != INF) dp[i][j] = min(best[i - k] + prefix[i][j] - prefix[i - k][j], dp[i][j]);
            best[i] = min(best[i], dp[i][j]);
        }
    }
    cout << best[n];
}
