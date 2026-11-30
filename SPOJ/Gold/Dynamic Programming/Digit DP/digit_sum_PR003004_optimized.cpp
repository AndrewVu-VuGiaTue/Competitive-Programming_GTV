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
 * Problem: Digit Sum
 * Platform: SPOJ
 * Problem ID: PR003004
 * Link: https://www.spoj.com/problems/PR003004/
 *
 * Approach 2: Optimized Digit DP with Contribution Counting
 *
 * Topics:
 *   - Dynamic Programming
 *   - Digit DP
 *   - Top-down DP / Memoization
 *   - State Dimension Reduction
 *   - Contribution Counting
 *   - Suffix Aggregation
 *   - Prefix Counting
 *   - Tight Bound Handling
 *
 * Approach:
 *   - Define F(N) as the total digit sum of all integers
 *     in the interval [1, N].
 *   - Transform the range query [A, B] into:
 *
 *         Answer = F(B) - F(A - 1)
 *
 *   - Unlike Approach 1, which tracks the cumulative digit
 *     sum as a DP dimension, this approach computes the
 *     contribution of each digit using suffix information.
 *
 *   - Eliminate the cumulative sum dimension by storing
 *     both the number of valid suffix completions and
 *     their total digit sum in each DP state.
 *
 * DP State:
 *   pair<ll, ll> dp[pos][tight] = {cnt, sum}
 *
 *   - pos: Current digit position.
 *   - tight: Whether the constructed prefix equals the
 *            corresponding prefix of the upper bound.
 *
 * DP Value:
 *   - cnt (first):
 *       Number of valid ways to complete the remaining digits.
 *
 *   - sum (second):
 *       Total digit sum of all valid suffix completions,
 *       excluding the contribution of previously chosen digits.
 *
 * Key Observations:
 *   - Digit sum is an additive property:
 *
 *       digitSum(prefix + suffix)
 *           = digitSum(prefix) + digitSum(suffix)
 *
 *   - Different prefixes with identical pos and tight states
 *     share the same set of valid suffix completions.
 *
 *   - If the current digit is d and there are cnt valid
 *     suffix completions, digit d appears exactly cnt times
 *     across those completed numbers.
 *
 *       Current digit contribution = d * cnt
 *
 *   - Therefore, the cumulative prefix sum does not need
 *     to be stored as a separate DP dimension.
 *
 *   - Leading zeros contribute nothing to the digit sum,
 *     so an additional "started" state is unnecessary.
 *
 * Recurrence:
 *   limit = tight ? digit[pos] : 9
 *
 *   For every digit d in [0, limit]:
 *
 *     next_tight = tight && (d == digit[pos])
 *
 *     child = dfs(pos + 1, next_tight)
 *
 *     res.first  += child.first
 *     res.second += child.second + d * child.first
 *
 * Base Case:
 *   If pos == L:
 *       return {1, 0}
 *
 *   - There is exactly one way to complete an empty suffix.
 *   - The digit sum of an empty suffix is zero.
 *
 * Initial State:
 *   dfs(0, 1)
 *
 *   F(N) = dfs(0, 1).second
 *
 * Mathematical Relationship with Approach 1:
 *
 *   dp1[pos][sum][tight]
 *       = dp2[pos][tight].second
 *         + sum * dp2[pos][tight].first
 *
 *   This relationship proves that the cumulative sum
 *   dimension can be eliminated by separating the prefix
 *   contribution from the suffix contribution.
 *
 * Complexity Analysis:
 *   Let L = maximum number of digits.
 *   Let D = number of possible digits (D = 10).
 *   Let T = number of test cases.
 *
 *   - pos dimension: O(L)
 *   - tight dimension: O(1)
 *   - Total DP states: O(L)
 *   - Transitions per state: O(D)
 *   - Each DP state stores two 64-bit integers.
 *   - Two DP runs per test case.
 *
 *   Time Complexity: O(T * D * L)
 *                    O(T * log B) for constant D = 10
 *
 *   Space Complexity: O(L)
 *                     O(log B)
 *
 *   Recursion Stack: O(L)
 *
 * Optimization over Approach 1:
 *
 *   Approach 1:
 *     State: dp[pos][sum][tight]
 *     Time:  O(T * D^2 * L^2)
 *     Space: O(D * L^2)
 *
 *   Approach 2:
 *     State: pair<ll, ll> dp[pos][tight]
 *     Time:  O(T * D * L)
 *     Space: O(L)
 *
 * Notes:
 *   - Reset the memoization table for every new upper bound.
 *   - Use explicit pair initialization for memoization.
 *   - The number zero is included in suffix counting,
 *     but contributes nothing to the final digit sum.
 *   - A 64-bit signed integer is sufficient under the
 *     given constraints.
 *   - This optimization is applicable when the tracked
 *     property is additive and can be separated into
 *     independent prefix and suffix contributions.
 */


 
// Define pair<ll,ll> dp[pos][tight] = {cnt , sum}

// pos: indicate the current position

// tight: check whether the current prefix has reached the upper prefix or not

// dp.first (cnt): indicate ways to complete the latter digits (different approach: get information from the suffix for the prefix)
// dp.second (sum): sum of the digits that suffix could create
pll dp[18][2];
string s; // upper bound in the string form for the interval [1, x]

pll dfs(ll pos, ll tight){
    // Base case
    if(pos == (ll)s.size()){
        return {1, 0};
        // There is only one way to complete the suffix: adding nothing -> 1 way
        // sum of the digits of an empty suffix = 0
    }

    // Memoization + Top-down DP
    pll &res = dp[pos][tight];
    if(res.first != -1) return res; // all the necessary states have been processed
    res = {0, 0}; // start processing
    
    ll limit = tight ? s[pos] - '0' : 9;
    for(ll d = 0; d <= limit; d++){
        ll next_tight = tight && (d == s[pos] - '0'); // the next digit is limited only when the current has reached the upper bound
        pll child = dfs(pos + 1, next_tight);

        // accumulate the number of valid completions
        res.first += child.first;

        // total digits contribution
        res.second += child.first * d + child.second; 
        // the current digit appear child.first time (number of valid suffix) -> contribution = child.first * d
    }
    return res;
}

// sum of digits of all numbers in the interval [1, x]
ll F(ll x){
    if(x <= 0) return 0; // as a (lower bound of the interval) could be 0 -> -1
    s = to_string(x);
    // Reset mannually for pair
    for(ll i = 0; i < 18; i++){
        for(ll j = 0; j < 2; j++) dp[i][j] = {-1, -1};
    }
    return dfs(0, 1).second; // start from the position 0 and an upper bound for the first digit
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll t; cin >> t;
    while(t--){
        ll a, b; cin >> a >> b;
        // Define function F(X) as the sum of digits of all numbers in the interval [1, X]
        ll ans = F(b) - F(a - 1);
        cout << ans << "\n";
    }
}

