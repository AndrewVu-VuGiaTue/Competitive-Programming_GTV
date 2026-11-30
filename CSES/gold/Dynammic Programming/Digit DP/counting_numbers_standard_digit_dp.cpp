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
 * Problem: Counting Numbers
 * Platform: CSES Problem Set
 * Category: Dynamic Programming
 * Problem ID: 2220
 * Link: https://cses.fi/problemset/task/2220
 *
 * Approach 1: Standard Digit DP with Previous Digit Tracking
 *
 * Topics:
 *   - Dynamic Programming
 *   - Digit DP
 *   - Top-down DP / Memoization
 *   - State Compression
 *   - Previous Digit Tracking
 *   - Prefix Counting
 *   - Tight Bound Handling
 *   - Leading Zero Handling
 *
 * Approach:
 *   - Define F(N) as the number of valid integers in [0, N],
 *     where no two adjacent digits are equal.
 *
 *   - Transform the range query [A, B] into:
 *
 *         Answer = F(B) - F(A - 1)
 *
 *   - Construct numbers digit by digit from left to right.
 *   - Track only the previous digit instead of storing
 *     the entire constructed prefix.
 *   - Reject invalid transitions immediately whenever two
 *     adjacent actual digits are equal.
 *   - Use memoization to avoid recomputing equivalent states.
 *
 * DP State:
 *   dp[pos][prev][tight][started]
 *
 *   - pos: Current digit position.
 *   - prev: Previously chosen digit.
 *   - tight: Whether the constructed prefix equals the
 *            corresponding prefix of the upper bound.
 *   - started: Whether a non-leading-zero digit has
 *              already been encountered.
 *
 * DP Value:
 *   Number of valid ways to complete the remaining digits
 *   given the information encoded in the current state.
 *
 * Key Observations:
 *   - The validity of the current digit depends only on
 *     the immediately preceding digit, not the entire prefix.
 *
 *   - Leading zeros are not considered actual digits.
 *     Therefore, repeated leading zeros must not violate
 *     the adjacent-digit restriction.
 *
 *   - A transition is invalid if:
 *
 *         started && d == prev
 *
 *   - When started == 0, the value of prev is irrelevant.
 *     Therefore, prev can safely be initialized to 0
 *     without requiring a sentinel value or index offset.
 *
 *   - All invalid numbers are excluded during transitions,
 *     so every state reaching the base case represents
 *     exactly one valid number.
 *
 * Recurrence:
 *   limit = tight ? digit[pos] : 9
 *
 *   For every digit d in [0, limit]:
 *
 *     if(started && d == prev):
 *         continue
 *
 *     next_tight   = tight && (d == digit[pos])
 *     next_started = started || (d != 0)
 *
 *     dp[pos][prev][tight][started] +=
 *         dfs(pos + 1, d, next_tight, next_started)
 *
 * Base Case:
 *   If pos == L:
 *       return 1
 *
 * Initial State:
 *   dfs(0, 0, 1, 0)
 *
 * Handling Zero:
 *   - The all-leading-zero path represents the integer 0,
 *     which is also a valid number.
 *
 *   - Consequently, F(N) counts valid integers in [0, N],
 *     rather than [1, N].
 *
 *   - Define F(N) = 0 for N < 0.
 *
 *   - When A > 0, the contribution of zero is included in
 *     both prefix counts and cancels out automatically.
 *
 *   - When A == 0, F(A - 1) = F(-1) = 0, ensuring that
 *     zero remains included in the final answer.
 *
 *   - In particular, F(0) = 1, not 0.
 *
 * Complexity Analysis:
 *   Let L = maximum number of digits.
 *   Let D = number of possible digits (D = 10).
 *
 *   - pos dimension: O(L)
 *   - prev dimension: O(D)
 *   - tight dimension: O(1)
 *   - started dimension: O(1)
 *
 *   - Total DP states: O(L * D)
 *   - Transitions per state: O(D)
 *   - Two independent DP runs for the range query.
 *
 *   Time Complexity: O(L * D^2)
 *                    O(log B) for constant D = 10
 *
 *   Space Complexity: O(L * D)
 *                     O(log B) for constant D = 10
 *
 *   Recursion Stack: O(L)
 *
 * Notes:
 *   - Reset the memoization table whenever the upper
 *     bound changes.
 *   - A 64-bit signed integer is sufficient under
 *     the given constraints (0 <= A <= B <= 10^18).
 *
 *   - The started dimension can be eliminated by using
 *     an additional sentinel value for prev.
 *
 *   - An alternative combinatorial approach can exploit
 *     the fact that every actual digit has exactly 9
 *     valid choices for the next digit, allowing suffix
 *     counts to be computed directly using powers of 9.
 */


 
// dp[pos][prev][tight][started]: the number of all the valid numbers
// pos: the current position of the number. 
// prev: the previous digit which has been used -> the current digit must be different from it
// tight: 0 or 1. 0 indicates that the prefix has not reached the upper bound yet, while 1 indicates that it has reached the upper bound
// started: 0 or 1 to indicate whether the number has escaped the state of leading zero or not
ll dp[20][10][2][2]; // dp in this problem only carries solutions given our current interest. Changing interest -> reset dp state
string s; // represent the upper bound of the interval in the string form 

ll dfs(ll pos, ll prev, ll tight, ll started){
    // Base case
    if(pos == (ll)s.size()) return 1; // the number reaching this state is a valid one. All the invalid have been removed before

    // Top-down DP + Memoization
    ll &res = dp[pos][prev][tight][started];
    if(res != -1) return res; // all the states has been reached before
    res = 0; // start procesing

    ll limit = tight ? s[pos] - '0' : 9;
    for(ll d = 0; d <= limit; d++){
        // this condition help protect the case of leading 0 with started
        if(started && d == prev) continue; // invalid case

        ll next_tight = tight && (d == s[pos] - '0'); // the next digit is limited only when the current has reached the upper bound
        ll next_started = started || (d != 0); // whether the number has escaped the leading zero state or not

        res += dfs(pos + 1, d, next_tight, next_started);
    }
    return res;
}
ll F(ll x){
    if(x < 0) return 0; // as the lower bound of interval could be 0
    memset(dp, -1, sizeof(dp)); // reset dp state each time the upper bound is changed
    s = to_string(x);
    return dfs(0, 0, 1, 0); // start from the position 0. Initally, there is not any digits has been used yet. 
    // 1 to set limit for the first digit and 0 means that the number is still in leading zero state
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll a, b; cin >> a >> b;
    // Function F(X): number of all the valid numbers in the interval [0, X]
    ll ans = F(b) - F(a - 1);
    cout << ans;
}

