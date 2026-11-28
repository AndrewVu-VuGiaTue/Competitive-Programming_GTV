#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 1e9 + 7;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
using pll = pair<ll,ll>;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
const ll six = 1e6;
/*
 * Problem: Space Jazz
 * Contest: SAPO 2015
 * Difficulty: Easy (USACO Guide - Gold)
 * Link: https://usaco.guide/gold/dp-ranges#problem-sapo-15-SpaceJazz
 *
 * Topics:
 *   - Dynamic Programming
 *   - Range DP / Interval DP
 *   - Bottom-Up DP
 *   - String Processing
 *   - Non-Crossing Matching
 *   - Interval Decomposition
 *
 * Approach:
 *   Define dp[l][r] as the minimum number of insertions
 *   required to transform substring s[l...r] into a valid
 *   Space Jazz string.
 *
 *   Base Cases:
 *     - dp[l][r] = 0 for l > r (empty interval).
 *     - dp[l][l] = 1 for a single-character interval.
 *
 *   Recurrence:
 *     Case 1: Insert a duplicate of s[l].
 *       dp[l][r] = 1 + dp[l + 1][r]
 *
 *     Case 2: Match s[l] with an existing character s[k],
 *             where l < k <= r and s[l] == s[k].
 *       dp[l][r] = min(dp[l][r],
 *                      dp[l + 1][k - 1] + dp[k + 1][r])
 *
 *   Key Observation:
 *     Matching two existing characters divides the current
 *     interval into two independent subintervals because
 *     valid character pairings cannot cross.
 *
 *     Process intervals in increasing order of length
 *     to ensure that all smaller subproblems have already
 *     been optimally solved before computing larger ones.
 *
 *   Final Answer:
 *     dp[1][n]
 *
 * Complexity:
 *   - Time:  O(N^3)
 *   - Space: O(N^2)
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s; cin >> s;
    ll n = s.size(); // length of the string
    
    // dp[l][r] means the minimum insertion needed for interval [l, r] to turn it into a valid string
    // processing smaller interval first before larger interval 
    // -> ensure all optimal solutions have been obtained in smaller tasks so that larger tasks have enough information to be updated
    // Two cases for the recurrence of dp[l][r]:
    // 1st: dp[l][r] = 1 + dp[l + 1][r], assuming that we need one more character which is the same as s[l] to turn it into valid interval
    // 2nd: dp[l][r] = dp[l + 1][k - 1] + dp[k + 1][r] + 0
    // This case means that in l, r interval we could use one of the already-existing character s[k] which is the same as s[l]
    // -> there is no need to add 1 (+ 1) -> now only considering the interval from l + 1 to k - 1 and from k + 1 to r 
    // to see how many insertions needed for them to be turned into valid string. However, since they belong to smaller interval groups
    // -> the information of them (min insertion) has already been obtained and ready for the update of dp[l][r]

    // Assuming string is 1-indexed
    vector<vector<ll>> dp(n + 2, vector<ll>(n + 2, 0)); // Base case 1st: for l > r -> dp[l][r] = 0 (empty intervals require no insertions)
    for(ll i = 1; i <= n; i++) dp[i][i] = 1; // Base case 2nd - need one insertion to turn dp[k][k] into a valid string
    
    for(ll len = 2; len <= n; len++){ // start from interval length = 2 as interval length = 1 belongs to base case 2nd
        for(ll l = 1; l + len - 1 <= n; l++){
            ll r = l + len - 1;
            // 1st recurrence: insert a copy of s[l]
            dp[l][r] = dp[l + 1][r] + 1;

            // 2nd recurrence: match s[l] with an existing character in the interval
            for(ll k = l + 1; k <= r; k++){
                if(s[l - 1] == s[k - 1]) dp[l][r] = min(dp[l][r], dp[l + 1][k - 1] + dp[k + 1][r]);
                
            }
        }
    }
    cout << dp[1][n];
}

