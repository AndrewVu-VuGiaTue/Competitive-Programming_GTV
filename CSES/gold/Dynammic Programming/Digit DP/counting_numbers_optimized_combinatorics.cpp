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
 * Approach 2: Combinatorial Counting with Prefix Traversal
 *
 * Topics:
 *   - Digit DP Optimization
 *   - Combinatorics
 *   - Counting Principle
 *   - Closed-form Counting
 *   - Prefix Counting
 *   - Lexicographical Enumeration
 *   - Power Precomputation
 *   - Early Termination
 *
 * Approach:
 *   - Define F(N) as the number of valid integers in [0, N],
 *     where no two adjacent digits are equal.
 *
 *   - Transform the range query [A, B] into:
 *
 *         Answer = F(B) - F(A - 1)
 *
 *   - Instead of explicitly maintaining Digit DP states,
 *     exploit the combinatorial structure of valid numbers
 *     to calculate the number of suffix completions directly.
 *
 * Mathematical Observations:
 *   - The first digit of a positive integer has 9 choices
 *     (digits 1 through 9).
 *
 *   - Every subsequent digit also has exactly 9 choices,
 *     since it must differ from the immediately preceding digit.
 *
 *   - Therefore, the number of valid positive integers
 *     containing exactly L digits is:
 *
 *         count(L) = 9^L
 *
 *   - Given a valid non-empty prefix and r remaining digits,
 *     the number of unrestricted valid suffix completions is:
 *
 *         suffix_count(r) = 9^r
 *
 *   - This observation eliminates the need for an explicit
 *     DP table or recursive memoization.
 *
 * Search Space Decomposition:
 *
 *   Case 1: Numbers with fewer digits than N
 *
 *     - All such numbers are automatically smaller than N.
 *     - If N contains L digits, their total contribution is:
 *
 *           sum(9^i), for i = 0 to L - 1
 *
 *     - The term 9^0 = 1 represents the integer zero.
 *
 *   Case 2: Numbers with exactly L digits
 *
 *     - Traverse the digits of N from left to right,
 *       maintaining a prefix equal to the prefix of N.
 *
 *     - At each position, enumerate valid digits strictly
 *       smaller than the corresponding digit of N.
 *
 *     - The first digit must be nonzero, and every chosen
 *       digit must differ from the previous digit.
 *
 *     - Once a smaller digit is chosen, the remaining
 *       suffix is no longer restricted by the upper bound.
 *
 *     - Each valid choice contributes:
 *
 *           9^(L - pos - 1)
 *
 *     - After counting all smaller choices, continue
 *       following the upper bound's prefix.
 *
 * Early Termination:
 *   - If two adjacent digits of N are equal, its current
 *     prefix becomes invalid.
 *
 *   - Every number extending that prefix is also invalid.
 *     Therefore, terminate the traversal immediately.
 *
 *   - This check must be performed AFTER counting valid
 *     digits strictly smaller than the current upper bound.
 *
 *   - For example, when N = 223:
 *       + Count valid numbers with prefix 1.
 *       + Count valid numbers with prefixes 20 and 21.
 *       + Stop upon reaching the invalid prefix 22.
 *
 * Inclusivity:
 *   - All numbers counted during prefix traversal are
 *     strictly smaller than N.
 *
 *   - If the traversal finishes without encountering an
 *     invalid prefix, N itself is valid.
 *
 *   - Return ans + 1 to include N in the final count.
 *
 * Edge Cases:
 *   - F(N) = 0 for N < 0.
 *   - F(0) = 1 because zero is a valid integer.
 *   - Leading zeros are avoided by counting numbers
 *     with different lengths separately.
 *
 * Relationship with Standard Digit DP:
 *   - Standard Digit DP explicitly explores both tight
 *     and non-tight states using recursive transitions.
 *
 *   - This approach evaluates the entire tight == 0
 *     subtree directly through the formula 9^r.
 *
 *   - Only the tight == 1 branch requires further traversal.
 *
 *   - Consequently, the explicit prev, tight, and started
 *     DP dimensions are no longer necessary.
 *
 * Precomputation:
 *   p9[0] = 1
 *   p9[i] = p9[i - 1] * 9
 *
 *   - Precompute integer powers of 9 to obtain each
 *     suffix contribution in O(1).
 *
 * Complexity Analysis:
 *   Let L = maximum number of digits.
 *   Let D = number of possible digits (D = 10).
 *
 *   - Power precomputation: O(L)
 *   - Counting shorter numbers: O(L)
 *   - Upper bound traversal: O(L)
 *   - Digit enumeration per position: O(D)
 *   - Suffix contribution per valid choice: O(1)
 *
 *   Time Complexity: O(L * D)
 *                    O(log B) for constant D = 10
 *
 *   Space Complexity: O(L)
 *                     O(log B)
 *
 * Optimization over Approach 1:
 *
 *   Approach 1 - Standard Digit DP:
 *     Time:  O(L * D^2)
 *     Space: O(L * D)
 *
 *   Approach 2 - Combinatorial Counting:
 *     Time:  O(L * D)
 *     Space: O(L)
 *
 *   - No recursion or memoization is required.
 *   - No DP table needs to be reset between prefix queries.
 *   - The improvement comes from replacing unrestricted
 *     DP transitions with a closed-form counting formula.
 *
 * Notes:
 *   - A 64-bit signed integer is sufficient under the
 *     given constraints (0 <= A <= B <= 10^18).
 *
 *   - Use integer multiplication instead of floating-point
 *     pow() to precompute powers accurately.
 *
 *   - Digit enumeration can be further optimized by
 *     calculating the number of valid smaller digits
 *     directly, reducing the time complexity to O(L).
 */


 
ll p9[20]{}; // precompute to store the power of 9, avoid calculating again
void precompute(){
    p9[0] = 1;
    for(ll i = 1; i <= 19; i++) p9[i] = p9[i - 1] * 9;
}
ll F(ll x){
    if(x < 0) return 0; // lower bound of the interval could be 0 (case: 0 - 1 = -1)
    if(x == 0) return 1;

    // Formula: Count of all the valid numbers with the length equal "len": 9 ^ len (power, not XOR)
    // For example, all the valid numbers with length of 4 could be represented as abcd
    // a: 9 ways (excluding 0) | b: 9 ways (excluding the number chosen in a) | c: 9 ways (the same reasoning as b, != b) | d: 9 ways (the same reasoning as b, != c)

    // Now there 2 cases to be considered:
    // 1st: the number has the length < length(x) -> the total contribution is sum of 9 ^ i with i ranging from 0 to length(x) - 1
    // 2nd: now an upper bound is introduced. This case considers all the numbers have the number of digits as x
    // (the first digit in this case != 0) If we choose a digit the has not reached its upper bound yet -> all the latter digits can choose any form they want
    // -> if there are r digits left -> 9 ^ r ways

    string s = to_string(x);
    ll n = s.size();
    ll ans = 0;

    // Handling the 1st case: valid numbers with fewer digits
    for(ll i = 0; i <= n - 1; i++) ans += p9[i]; // considering p9[0] = 1 as this case represents the case of 0

    // Handling the 2nd case: valid numbers with equal digits
    ll prev = -1;
    for(ll pos = 0; pos < n; pos++){
        ll upper = s[pos] - '0'; // upper bound for current digit
        ll remaining = n - pos - 1; // r digits left

        // Enumerate all valid digits < upper bound 
        ll lower = (pos == 0) ? 1 : 0; 
        for(ll cur = lower; cur < upper; cur++){
            if(cur == prev) continue;
            ans += p9[remaining];
        }
        // Considering the case x = 223. When the prefix "22" is invalid, we cannot take the latter digits (suffix) into consideration
        if(upper == prev) return ans; // return immediately

        // Update prev
        prev = upper;
    }
    return ans + 1; // +1 as X also contributes to the answer
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    precompute();
    ll a, b; cin >> a >> b;
    // Function F(X): number of all the valid numbers in the interval [0, X]
    ll ans = F(b) - F(a - 1);
    cout << ans;
}

