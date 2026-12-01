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
 * Problem: 248
 * Contest: USACO 2016 US Open - Gold
 * Problem 3
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=647
 *
 * Approach: Range DP with Last Operation Decomposition
 *
 * Topics:
 *   - Dynamic Programming
 *   - Range DP / Interval DP
 *   - Bottom-up DP
 *   - Length-first Traversal
 *   - Last Operation Decomposition
 *   - Optimal Substructure
 *   - Split Point Enumeration
 *   - State Validity Tracking
 *   - Mathematical Invariant
 *
 * Objective:
 *   Given a sequence of integers, two adjacent elements
 *   with the same value x can be merged into one element
 *   with value x + 1.
 *
 *   Find the maximum value that can be obtained through
 *   any sequence of valid merge operations.
 *
 * DP State:
 *   dp[l][r]
 *
 *   - l: Left endpoint of the interval.
 *   - r: Right endpoint of the interval.
 *
 * DP Value:
 *   The resulting value after completely reducing
 *   the interval [l, r] into exactly one element.
 *
 *   If the interval cannot be completely reduced:
 *
 *       dp[l][r] = -1
 *
 *   Note that dp[l][r] does NOT represent the maximum
 *   individual value obtainable anywhere inside [l, r].
 *   The entire interval must be reduced to one element.
 *
 * Base Case:
 *
 *   dp[i][i] = a[i]
 *
 *   - A single element is already a fully reduced interval.
 *   - Initialize all other states to -1.
 *   - Include every original element in the global maximum
 *     because no merge operation may be possible.
 *
 * Key Observation - Last Operation Decomposition:
 *   Instead of determining which elements should be
 *   merged first, consider the final merge operation.
 *
 *   If [l, r] can be completely reduced to one element,
 *   there must exist a split point k such that:
 *
 *       l <= k < r
 *
 *   Both subintervals [l, k] and [k + 1, r] must:
 *
 *     1. Be completely reducible into one element.
 *     2. Produce exactly the same value.
 *
 *   These two resulting elements can then be merged
 *   into a single element with their value increased by 1.
 *
 * Recurrence:
 *   For every split point k in [l, r - 1]:
 *
 *     if(dp[l][k] != -1 &&
 *        dp[k + 1][r] != -1 &&
 *        dp[l][k] == dp[k + 1][r]):
 *
 *         dp[l][r] = max(dp[l][r], dp[l][k] + 1)
 *
 *   If no valid split point exists, dp[l][r] remains -1.
 *
 * DP Traversal Order:
 *
 *   for len = 2 to N:
 *       for l = 1 to N - len + 1:
 *           r = l + len - 1
 *
 *           for k = l to r - 1:
 *               process dp[l][r]
 *
 *   - Both subintervals are strictly shorter than [l, r].
 *   - Processing intervals in increasing order of length
 *     guarantees that all required dependencies have
 *     already been computed.
 *
 * Why Greedy Fails:
 *   The order of merge operations affects the maximum
 *   value that can be obtained.
 *
 *   Example:
 *       a = [1, 1, 1, 2]
 *
 *   Greedy merging from left to right:
 *
 *       [1, 1, 1, 2]
 *       [2, 1, 2]
 *
 *       Maximum value = 2
 *
 *   Optimal merging:
 *
 *       [1, 1, 1, 2]
 *       [1, 2, 2]
 *       [1, 3]
 *
 *       Maximum value = 3
 *
 *   Range DP considers all possible final split points,
 *   ensuring that an optimal merge structure is found.
 *
 * Mathematical Invariant:
 *   Assign each element x a weight of 2^x.
 *
 *   Every valid merge preserves the total weight:
 *
 *       2^x + 2^x = 2^(x + 1)
 *
 *   Therefore, if an interval [l, r] can be completely
 *   reduced to a single value v, then:
 *
 *       2^v = sum(2^a[i]), for i in [l, r]
 *
 *   Since the original interval is fixed, its total
 *   weight is also fixed.
 *
 *   Consequently:
 *     - A completely reducible interval has a unique
 *       resulting value, regardless of merge order.
 *     - Only one value needs to be stored per DP state.
 *     - Once a valid split point is found, the inner
 *       loop may optionally terminate early.
 *
 *   However, having a total weight that is a power of 2
 *   is only a necessary condition, not a sufficient one,
 *   because merges must respect adjacency restrictions.
 *
 * Final Answer:
 *
 *   ans = max(dp[l][r]), for all 1 <= l <= r <= N
 *
 *   - The objective is to maximize any obtainable element,
 *     not necessarily to reduce the entire sequence.
 *
 *   - Therefore, dp[1][N] is not necessarily the answer.
 *   - Maintain a global maximum during initialization
 *     and every successful DP transition.
 *
 * Complexity Analysis:
 *   Let N = number of elements (N <= 248).
 *
 *   - Number of interval states: O(N^2)
 *   - Possible split points per interval: O(N)
 *   - Work per transition: O(1)
 *
 *   Total split point examinations without early stopping:
 *
 *       sum((N - len + 1) * (len - 1))
 *       = N * (N - 1) * (N + 1) / 6
 *
 *   Time Complexity: O(N^3)
 *
 *   Space Complexity: O(N^2)
 *
 * Notes:
 *   - The DP table uses 1-based indexing.
 *   - The input vector uses 0-based indexing.
 *   - Initialize dp[i][i] = a[i - 1].
 *   - Use -1 to represent non-reducible intervals.
 *   - Split point k must satisfy l <= k < r.
 *   - Both subintervals must be non-empty.
 *   - No recursion or memoization is required.
 *
 * Status: Accepted (AC)
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("248.in", "r", stdin); freopen("248.out", "w", stdout);
    ll n; cin >> n;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // Define dp[l][r] as the final value after cutting off the interval [l, r] into just only one number
    // If cannot shave off into 1 value -> dp[l][r] = -1
    vector<vector<ll>> dp(250, vector<ll>(250, -1));

    // In this problem, not every interval could be compressed into a single value -> use ans to store the solution
    ll ans = -1;

    // Base case - Using 1-index
    for(ll i = 1; i <= n; i++){
        dp[i][i] = a[i - 1]; // the final value of the interval [k, k] is a[k - 1]
        ans = max(ans, a[i - 1]); // we also need to take into consideration the case that there is not any available merge
    }

    // Bottom-up DP
    for(ll len = 2; len <= n; len++){
        for(ll l = 1; l + len - 1 <= n; l++){
            ll r = l + len - 1;

            // Last Operation Decomposition
            // To achieve final value on the interval [l, r] -> before that there must be a value k where the interval [l, k] and [k + 1, r] are merged
            for(ll k = l; k < r; k++){ // < r is true because when k reach r -> dp[l][r] = dp[l][r] + 1 // invalid update
                if(dp[l][k] != -1 && dp[k + 1][r] != -1 && dp[l][k] == dp[k + 1][r]){  // satisfy the condition to be merged
                    dp[l][r] = max(dp[l][r], dp[l][k] + 1);
                    ans = max(ans, dp[l][r]);
                }
            }
        }
    }
    cout << ans;
}
