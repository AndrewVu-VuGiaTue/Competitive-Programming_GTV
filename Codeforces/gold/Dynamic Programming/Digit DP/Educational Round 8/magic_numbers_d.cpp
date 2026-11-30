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
 * Problem: Magic Numbers
 * Platform: Codeforces
 * Problem ID: 628D
 * Link: https://codeforces.com/contest/628/problem/D
 *
 * Approach: Digit DP with Modular Remainder Tracking
 *
 * Topics:
 *   - Dynamic Programming
 *   - Digit DP
 *   - Top-down DP / Memoization
 *   - Modular Arithmetic
 *   - Modular Equivalence
 *   - State Compression
 *   - Remainder Tracking
 *   - Position Parity
 *   - Prefix Counting
 *   - Tight Bound Handling
 *
 * Objective:
 *   Count the number of d-magic integers in the interval
 *   [A, B] that are divisible by M.
 *
 *   A d-magic number satisfies:
 *     - Digit d must appear at every even position.
 *     - Digit d must not appear at any odd position.
 *
 *   Positions in the problem statement are 1-indexed.
 *
 * Approach:
 *   - A and B may contain up to 2000 digits, making
 *     direct integer representation impossible.
 *
 *   - Instead of storing the actual value of the
 *     constructed prefix, store its remainder modulo M.
 *
 *   - Construct numbers digit by digit from left to right,
 *     rejecting invalid d-magic transitions immediately.
 *
 *   - Use memoization to count valid suffix completions
 *     without repeatedly processing equivalent prefixes.
 *
 *   - Since A and B have the same number of digits,
 *     only numbers of that fixed length need to be counted.
 *
 * DP State:
 *   dp[pos][rem][tight]
 *
 *   - pos: Current digit position.
 *   - rem: Remainder of the constructed prefix modulo M.
 *   - tight: Whether the constructed prefix equals the
 *            corresponding prefix of the upper bound.
 *
 * DP Value:
 *   Number of valid ways to complete the remaining digits
 *   such that the resulting number is d-magic and divisible
 *   by M, taken modulo 10^9 + 7.
 *
 * Mathematical Observation:
 *   Suppose the current prefix has numerical value X.
 *   Appending a digit k produces:
 *
 *       X_new = 10 * X + k
 *
 *   By modular arithmetic:
 *
 *       (10 * X + k) % M
 *         = (10 * (X % M) + k) % M
 *
 *   Therefore, if rem = X % M:
 *
 *       next_rem = (10 * rem + k) % M
 *
 *   The actual numerical value of X is unnecessary.
 *
 *   Since:
 *
 *       0 <= rem < M
 *
 *   the remainder dimension requires only O(M) states,
 *   even when the constructed number has thousands of digits.
 *
 * State Compression:
 *   - Two prefixes with identical remainders modulo M
 *     will continue to have identical remainders after
 *     appending the same suffix.
 *
 *   - Therefore, prefixes sharing the same pos, rem,
 *     and tight states have identical valid completions.
 *
 *   - This modular equivalence allows exponentially many
 *     possible prefixes to be compressed into O(L * M)
 *     DP states.
 *
 * d-Magic Restriction:
 *   Using zero-based indexing:
 *
 *     pos % 2 == 0:
 *         k must be different from d.
 *
 *     pos % 2 == 1:
 *         k must be equal to d.
 *
 *   Invalid transitions are rejected immediately:
 *
 *     if(pos % 2 == 0 && k == d) continue;
 *     if(pos % 2 == 1 && k != d) continue;
 *
 *   No additional DP dimension is required because the
 *   parity of each position is already determined by pos.
 *
 * Leading Zero Handling:
 *   - A and B have the same number of digits.
 *   - Only numbers of exactly that length are considered.
 *   - Therefore, the first digit must be nonzero.
 *
 *       lower = (pos == 0) ? 1 : 0
 *
 *   - An additional "started" state is unnecessary.
 *
 * Recurrence:
 *   limit = tight ? digit[pos] : 9
 *   lower = (pos == 0) ? 1 : 0
 *
 *   For every digit k in [lower, limit]:
 *
 *     Reject k if it violates the d-magic condition.
 *
 *     next_tight = tight && (k == digit[pos])
 *     next_rem   = (10 * rem + k) % M
 *
 *     dp[pos][rem][tight] +=
 *         dfs(pos + 1, next_rem, next_tight)
 *
 *     dp[pos][rem][tight] %= MOD
 *
 * Base Case:
 *   If pos == L:
 *       return rem == 0
 *
 *   - Every number reaching the base case already
 *     satisfies the d-magic restriction.
 *   - Only the divisibility condition remains to be checked.
 *
 * Initial State:
 *   dfs(0, 0, 1)
 *
 * Range Query Transformation:
 *   Define F(X) as the number of valid integers having
 *   exactly L digits and not exceeding X.
 *
 *   Normally, a range query can be expressed as:
 *
 *       Answer = F(B) - F(A - 1)
 *
 *   However, A may contain up to 2000 digits, making
 *   direct integer subtraction impractical.
 *
 *   Instead, use:
 *
 *       Answer = F(B) - F(A) + valid(A)
 *
 *   where valid(A) returns 1 if A is both d-magic and
 *   divisible by M, and returns 0 otherwise.
 *
 *   This avoids implementing string subtraction or
 *   arbitrary-precision integer arithmetic.
 *
 * Modular Arithmetic:
 *   Two different moduli are used for different purposes:
 *
 *   - M:
 *       Tracks the remainder of the constructed number
 *       to determine whether it is divisible by M.
 *
 *   - MOD = 10^9 + 7:
 *       Keeps the number of valid solutions within
 *       the required output modulus.
 *
 *   Since modular subtraction may produce a negative value:
 *
 *       Answer = (F(B) - F(A) + valid(A) + MOD) % MOD
 *
 * Complexity Analysis:
 *   Let L = number of digits (L <= 2000).
 *   Let M = divisor (M <= 2000).
 *   Let D = number of possible digits (D = 10).
 *
 *   - pos dimension: O(L)
 *   - rem dimension: O(M)
 *   - tight dimension: O(1)
 *   - Total DP states: O(L * M)
 *   - Transitions per state: O(D)
 *   - Two independent DP runs for F(A) and F(B).
 *   - Checking valid(A): O(L)
 *
 *   Time Complexity: O(L * M * D)
 *                    O(L * M) for constant D = 10
 *
 *   Space Complexity: O(L * M)
 *
 *   Recursion Stack: O(L)
 *
 * Notes:
 *   - No Big Integer implementation is required.
 *   - Reset the memoization table whenever the upper
 *     bound changes.
 *   - Distinguish the target digit d from the candidate
 *     digit k during transitions.
 *   - Each DP value is smaller than MOD, so an int
 *     DP table is also sufficient.
 *   - Space complexity can be further reduced to O(M)
 *     using Bottom-up DP with rolling arrays.
 */


 
// Define: dp[pos][remainder][tight]
// pos: indicate the current position of a digit in the number we are checking

// remainder: this value cannot exceed m <= 2000 -> do not worry about Memory Limit Exceeded
// remainder: indicates the remainder of current prefix when being modulo m

// tight: 0 or 1. Indicate whether the current prefix has reached its upper bound or not. (0: no | 1: yes)
ll dp[2005][2005][2]; // dp in this problem only carries the solution to our current interest -> changing interest means resetting dp
string s; // temporary string
ll m, d; 

ll dfs(ll pos, ll rem, ll tight){
    if(pos == (ll)s.size()) return rem == 0; // all the numbers reaching base case are valid as the invalid have already been removed before
    
    // Top-down DP + Memoization
    ll &res = dp[pos][rem][tight];
    if(res != -1) return res; // all the states have been reached 
    res = 0; // start processing

    ll limit = tight ? s[pos] - '0' : 9;
    ll lower = (pos == 0) ? 1 : 0; // As the number of digits has been pre-determined -> the first digit must be != 0
    for(ll k = lower; k <= limit; k++){
        if(pos % 2 == 0 && k == d) continue; // the condition to check for d-magic
        if(pos % 2 != 0 && k != d) continue; // the condition to check for d-magic

        ll next_tight = tight && (k == s[pos] - '0'); // the next digit is limited only when the current has reached its upper bound
        
        // This formula is derived by the following property:
        // Suppose we have the prefix x. If we add the digit k behind the prefix x
        // -> that number when being modulo by m is: 10x + k (mod m) -> remove the need for Big Integer as we only care about the remainder to reach 0 or not
        ll next_rem = (rem * 10 + k) % m;

        res += dfs(pos + 1, next_rem, next_tight);
        res %= MOD;
    }
    return res;
}
ll F(string &x){
    s = x;
    memset(dp, -1, sizeof(dp)); // reset dp every time our interest changes
    return dfs(0, 0, 1); // start from position 0, with remainder = 0 (empty), and the upper bound for the first digit
}
bool valid(string &x){
    ll rem = 0; // remainder of x dividing by m

    for(ll pos = 0; pos < (ll)x.size(); pos++){
        ll k = x[pos] - '0';
        if(pos % 2 == 0 && k == d) return false; // d-magic check
        if(pos % 2 == 1 && k != d) return false; // d-magic check

        rem = (rem * 10 + k) % m;
    }
    return rem == 0; // divisible by m or not?
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> m >> d;
    // There are two tasks we need to solve in this problem:
    // 1st: d-magic condition
    // 2nd: a valid number must be a multiple of m

    // As a, b can contain up to 2000 digits -> use string to store
    string a, b; cin >> a >> b;

    // Define function F(X) is the number of valid numbers having length L (length of X), and their value do not exceed X
    // Use this definition as a and b share the same number of digits
    // Take valid(a) into consideration to check whether a is valid number. If yes valid(a) = 1, no valid(a) = 0
    ll ans = (F(b) - F(a) + valid(a) + MOD) % MOD; // offset for negativity
    cout << ans;
}
