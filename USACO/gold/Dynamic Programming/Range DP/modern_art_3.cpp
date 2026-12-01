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
 * Problem: Clear the Multiset of Colors / Brush Stroke Minimization
 * Approach: Range DP with Operation Sharing
 *
 * Topics:
 *   - Dynamic Programming
 *   - Range DP / Interval DP
 *   - Bottom-up DP
 *   - Length-first Traversal
 *   - Optimal Substructure
 *   - Operation Sharing
 *   - State Transition Optimization
 *
 * Objective:
 *   Find the minimum number of brush strokes required
 *   to paint the entire array into the desired sequence
 *   of colors, allowing previously painted positions
 *   to be overwritten.
 *
 * DP State:
 *   dp[l][r]
 *
 *   - l: Left endpoint of the interval.
 *   - r: Right endpoint of the interval.
 *
 *   DP Value:
 *   Minimum number of brush strokes required to paint
 *   the interval [l, r] into its desired configuration.
 *
 * Base Cases:
 *   dp[i][i] = 1
 *   dp[l][r] = 0, if l > r
 *
 *   - A single position requires exactly one operation.
 *   - An empty interval requires no operations.
 *
 * Approach:
 *   - Process intervals in increasing order of length
 *     to ensure that all smaller subproblems have already
 *     been computed before processing the current interval.
 *
 *   - For each interval [l, r], consider two cases:
 *
 * Case 1: Paint the leftmost position separately
 *
 *   dp[l][r] = 1 + dp[l + 1][r]
 *
 *   - Use one independent brush stroke to paint a[l].
 *   - Optimally process the remaining interval [l + 1, r].
 *
 * Case 2: Reuse an existing brush stroke
 *
 *   For every k satisfying:
 *
 *       l < k <= r
 *       a[l] == a[k]
 *
 *   Update:
 *
 *       dp[l][r] = min(dp[l][r],
 *                      dp[l + 1][k - 1] + dp[k][r])
 *
 *   - Since a[l] and a[k] have the same target color,
 *     the brush stroke responsible for painting position k
 *     can be extended to cover position l.
 *
 *   - The intermediate interval [l + 1, k - 1]
 *     can be painted independently afterward.
 *
 *   - dp[k][r] already includes the operation required
 *     to paint position k.
 *
 *   - Therefore, no additional operation is required
 *     to paint position l.
 *
 * Important Observation:
 *   The following recurrence is insufficient:
 *
 *       dp[l + 1][k - 1] + dp[k + 1][r] + 1
 *
 *   Although it merges positions l and k into one operation,
 *   it prevents position k from sharing its brush stroke
 *   with other positions in the remaining right interval.
 *
 *   The correct recurrence preserves position k:
 *
 *       dp[l + 1][k - 1] + dp[k][r]
 *
 *   This allows a single brush stroke to contribute
 *   to multiple positions with the same target color.
 *
 * Example:
 *   a = [1, 2, 1, 2, 1]
 *
 *   Optimal painting sequence:
 *
 *       Operation 1: [1, 1, 1, 1, 1]
 *       Operation 2: [1, 2, 1, 1, 1]
 *       Operation 3: [1, 2, 1, 2, 1]
 *
 *   Using k = 3:
 *
 *       dp[1][5] = dp[2][2] + dp[3][5]
 *                = 1 + 2
 *                = 3
 *
 * DP Traversal Order:
 *   for len = 2 to N:
 *       for l = 1 to N - len + 1:
 *           r = l + len - 1
 *           process dp[l][r]
 *
 *   - Both subproblems [l + 1, k - 1] and [k, r]
 *     are strictly shorter than [l, r].
 *
 *   - Increasing-length traversal guarantees that
 *     every required dependency has already been computed.
 *
 * Final Answer:
 *   dp[1][N]
 *
 * Complexity Analysis:
 *   Let N = number of positions in the array.
 *
 *   - Number of interval states: O(N^2)
 *   - Matching positions per state: O(N)
 *   - Work per transition: O(1)
 *
 *   Time Complexity: O(N^3)
 *
 *   Space Complexity: O(N^2)
 *
 * Notes:
 *   - The DP table uses 1-based indexing.
 *   - The input vector uses 0-based indexing.
 *   - Access a[l - 1] and a[k - 1] when comparing colors.
 *   - Zero initialization handles empty intervals.
 *   - Consecutive identical colors can optionally be
 *     compressed to reduce the effective input size.
 *
 * Status: Accepted (AC)
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<ll> a(n); 
    for(auto &x : a) cin >> x;

    // Define dp[l][r] as min number of brush strokes needed to paint the interval [l, r]
    // -> answer is dp[1][r]
    vector<vector<ll>> dp(n + 2, vector<ll>(n + 2, 0)); // this initialization has covered the case of empty array where l > r -> dp[l][r] = 0

    // Base case + Assuming the array is 1-indexed
    for(ll i = 1; i <= n; i++) dp[i][i] = 1; // need one operation to paint the position i

    for(ll len = 2; len <= n; len++){
        for(ll l = 1; l + len - 1 <= n; l++){
            ll r = l + len - 1; // upper bound
            // There are 2 cases taken into consideration
            // 1st: need one more operation to paint a new one (s[l])
            dp[l][r] = 1 + dp[l + 1][r];

            // 2nd: match s[l] with an existing number in the interval (s[k])
            for(ll k = l + 1; k <= r; k++){
                if(a[l - 1] == a[k - 1]) dp[l][r] = min(dp[l][r], dp[l + 1][k - 1] + dp[k][r]);
                // As all intervals smaller than [l, r] have been processed -> complete information to update dp[l][r]
                // The reason for 2nd recurrence is that dp[k][r] already includes the min operation to turn the range into a vald one
            }
        }
    }
    cout << dp[1][n];
}

