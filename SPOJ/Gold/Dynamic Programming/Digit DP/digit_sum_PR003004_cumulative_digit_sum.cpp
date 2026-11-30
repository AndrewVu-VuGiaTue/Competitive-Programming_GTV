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
 * Approach 1: Digit DP with Cumulative Sum State
 *
 * Topics:
 *   - Dynamic Programming
 *   - Digit DP
 *   - Top-down DP / Memoization
 *   - State Compression
 *   - Prefix Sum Transformation
 *   - Cumulative Digit Sum
 *   - Tight Bound Handling
 *
 * Approach:
 *   - Define F(N) as the total digit sum of all integers
 *     in the interval [1, N].
 *   - Transform the range query [A, B] into:
 *
 *         Answer = F(B) - F(A - 1)
 *
 *   - Construct numbers digit by digit from left to right.
 *   - Track the cumulative digit sum of the current prefix
 *     and whether that prefix is restricted by the upper bound.
 *   - Use memoization to avoid recomputing equivalent states.
 *
 * DP State:
 *   dp[pos][sum][tight]
 *
 *   - pos: Current digit position.
 *   - sum: Cumulative digit sum of the constructed prefix.
 *   - tight: Whether the constructed prefix is equal to
 *            the corresponding prefix of the upper bound.
 *
 *   DP Value:
 *   The total digit sum of all numbers that can be completed
 *   from the current state, including the prefix contribution.
 *
 * Key Observations:
 *   - Although N can be as large as 10^15, the number of
 *     digits is at most 16.
 *   - Each digit contributes at most 9 to the cumulative sum.
 *
 *         0 <= sum <= 9 * L
 *
 *   - Therefore, the cumulative sum dimension is O(L),
 *     rather than O(N), where L is the number of digits.
 *   - Leading zeros contribute nothing to the digit sum,
 *     so an additional "started" state is unnecessary.
 *   - Unlike counting DP, the base case returns the
 *     accumulated digit sum instead of a boolean value.
 *   - Prefixes with identical DP states share the same
 *     total contribution from all valid completions.
 *
 * Recurrence:
 *   limit = tight ? digit[pos] : 9
 *
 *   For every digit d in [0, limit]:
 *
 *     next_sum   = sum + d
 *     next_tight = tight && (d == digit[pos])
 *
 *     dp[pos][sum][tight] +=
 *         dfs(pos + 1, next_sum, next_tight)
 *
 * Base Case:
 *   If pos == L:
 *       return sum
 *
 * Initial State:
 *   dfs(0, 0, 1)
 *
 * Complexity Analysis:
 *   Let L = maximum number of digits.
 *   Let D = number of possible digits (D = 10).
 *   Let T = number of test cases.
 *
 *   - pos dimension: O(L)
 *   - sum dimension: O(D * L)
 *   - tight dimension: O(1)
 *   - Total DP states: O(D * L^2)
 *   - Transitions per state: O(D)
 *   - Two DP runs per test case.
 *
 *   Time Complexity: O(T * D^2 * L^2)
 *                    O(T * log^2 B) for constant D = 10
 *
 *   Space Complexity: O(D * L^2)
 *                     O(log^2 B) for constant D = 10
 *
 *   Recursion Stack: O(L)
 *
 * Notes:
 *   - No offset is required because the cumulative sum
 *     is always non-negative.
 *   - Reset the memoization table for every new upper bound.
 *   - A 64-bit signed integer is sufficient under the
 *     given constraints.
 *   - This approach can be further optimized by storing
 *     both the number of valid completions and their total
 *     digit sum in each state, eliminating the sum dimension.
 */



// Define dp[pos][sum][tight] as the sum of digits of all numbers in the interval we're interested

// pos: indicate the current position of the number

// sum: indicate the sum of all prefix from the position 1 to the position pos (these prefix could share the same sum)
// upper bound of sum could not exceed 150 as there are maximum of 16 digits in the number (problem's constraints ~ <= 10^15)
// -> max sum = 9 * 16 = 144

// tight: only carry 0 or 1 
// 0 means that there is not an upper bound for current digit, while 1 means that an upper bound exists
// For example: if N = 369. We could represent it in the form of abc
// If a = 0, 1, 2 -> there is no upper bound for the latter digits
// If a = 3 -> b cannot surpass 6 (an upper bound)
ll dp[18][150][2]; // dp in this problem only carries the solution of our current interest, not all optimal solutions
string s; // string to represent the upper bound of the interval we're interested in the string form

ll dfs(ll pos, ll sum, ll tight){
    // Base case
    if(pos == (ll)s.size()) return sum; // return the sum from position 1 to position n

    // Memoization
    ll &res = dp[pos][sum][tight];
    if(res != -1) return res; // all the states have been reached, giving the solution
    res = 0; // start processing

    ll limit = tight ? s[pos] - '0' : 9; // upper bound for the current position
    for(ll d = 0; d <= limit; d++){
        ll next_tight = tight && (d == s[pos] - '0'); // the next digit is limited only when the the previous has reached the upper bound
        ll next_sum = sum + d;
        res += dfs(pos + 1, next_sum, next_tight);
    }
    return res;
}

// Define function F(X) as the sum of digits of all numbers in the interval [1, X]
ll F(ll x){
    if(x <= 0) return 0; // a could be 0 -> a - 1 = -1 
    s = to_string(x);
    ll ans = 0;
    memset(dp, -1, sizeof(dp)); // reset everytime the interest changes
    ans += dfs(0, 0, 1); // start from position 0, sum = 0, and an upper bound for the first digit
    return ans;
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

