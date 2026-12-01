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
 * Problem: Empty String
 * Platform: CSES Problem Set
 * Category: Dynamic Programming
 * Problem ID: 1080
 * Link: https://cses.fi/problemset/task/1080
 *
 * Approach: Range DP + Combinatorial Interleaving
 *
 * Topics:
 *   - Dynamic Programming
 *   - Range DP / Interval DP
 *   - Counting DP
 *   - Bottom-up DP
 *   - Length-first Traversal
 *   - Fixed Endpoint Pairing
 *   - Last Operation Decomposition
 *   - Combinatorics
 *   - Multiplication Principle
 *   - Binomial Coefficients
 *   - Pascal's Triangle
 *   - Modular Arithmetic
 *   - Parity Optimization
 *   - Double Counting Prevention
 *
 * Objective:
 *   Given a string S, count the number of ways to
 *   completely remove the string by repeatedly deleting
 *   two adjacent identical characters.
 *
 *   Return the answer modulo 10^9 + 7.
 *
 * DP State:
 *   dp[l][r]
 *
 *   - l: Left endpoint of the substring.
 *   - r: Right endpoint of the substring.
 *
 * DP Value:
 *   Number of valid sequences of operations that
 *   completely remove the substring S[l...r].
 *
 * Base Cases:
 *
 *   dp[i][i - 1] = 1
 *   dp[i][i] = 0
 *
 *   - An empty interval has exactly one valid way
 *     to be removed: performing no operations.
 *
 *   - A single character cannot be removed because
 *     every operation deletes exactly two characters.
 *
 *   - All odd-length intervals have zero valid solutions.
 *
 * Generalized Base Case:
 *   Initializing empty intervals to 1 allows the
 *   recurrence to automatically handle adjacent pairs.
 *
 *   Example: S = "aa"
 *
 *       dp[1][2] = dp[2][1] * dp[3][2] * C(1, 1)
 *                = 1 * 1 * 1
 *                = 1
 *
 *   No separate initialization for equal adjacent
 *   characters is necessary.
 *
 * Key Observation - Fixed Endpoint Pairing:
 *   In every valid removal sequence, the leftmost
 *   character S[l] must eventually be deleted together
 *   with exactly one matching character S[k].
 *
 *   Required condition:
 *
 *       S[l] == S[k]
 *
 *   To make S[l] and S[k] adjacent, all characters
 *   strictly between them must be removed first.
 *
 *   This decomposes the interval into two independent
 *   groups of operations.
 *
 * Group A:
 *   - Remove the inner interval [l + 1, k - 1].
 *   - Then remove the matching pair (l, k).
 *
 *   Number of operations:
 *
 *       p = (k - l + 1) / 2
 *
 *   Number of internal removal sequences:
 *
 *       ways_A = dp[l + 1][k - 1]
 *
 *   Removing the pair (l, k) must be the final
 *   operation within Group A.
 *
 * Group B:
 *   - Completely remove the suffix [k + 1, r].
 *
 *   Number of operations:
 *
 *       q = (r - k) / 2
 *
 *   Number of internal removal sequences:
 *
 *       ways_B = dp[k + 1][r]
 *
 * Combinatorial Interleaving:
 *   Although operations within each group must preserve
 *   their internal relative order, operations belonging
 *   to different groups can be freely interleaved.
 *
 *   Given:
 *
 *       Group A: p operations
 *       Group B: q operations
 *
 *   The total number of operations is:
 *
 *       p + q = (r - l + 1) / 2
 *
 *   Choose p positions among the p + q available
 *   positions for the operations belonging to Group A.
 *
 *   The remaining q positions belong to Group B.
 *
 *   Number of interleavings:
 *
 *       C(p + q, p) = C(p + q, q)
 *
 *   By the multiplication principle:
 *
 *       Total ways = ways_A * ways_B * C(p + q, p)
 *
 * Recurrence:
 *   For every valid matching position k:
 *
 *       l < k <= r
 *       S[l] == S[k]
 *       (k - l + 1) % 2 == 0
 *
 *   Define:
 *
 *       p = (k - l + 1) / 2
 *       q = (r - k) / 2
 *
 *   Update:
 *
 *       dp[l][r] += dp[l + 1][k - 1]
 *                 * dp[k + 1][r]
 *                 * C(p + q, p)
 *
 *   All calculations are performed modulo MOD.
 *
 * Double Counting Prevention:
 *   Enumerating arbitrary split points may count the
 *   same removal sequence multiple times.
 *
 *   Instead, fix the leftmost character S[l] and
 *   enumerate its unique matching partner S[k].
 *
 *   Every valid removal sequence determines exactly
 *   one partner k for the original position l.
 *
 *   Therefore, the sets of removal sequences belonging
 *   to different matching positions are disjoint.
 *
 *   Each valid sequence is counted exactly once.
 *
 * Example - Combinatorial Interleaving:
 *   S = "abbacc"
 *
 *   Match the first 'a' with the second 'a'.
 *
 *   Group A:
 *       A1: Remove "bb".
 *       A2: Remove "aa".
 *
 *   Group B:
 *       B1: Remove "cc".
 *
 *   A1 must always occur before A2.
 *   However, B1 can be interleaved freely.
 *
 *   Valid operation sequences:
 *
 *       A1 -> A2 -> B1
 *       A1 -> B1 -> A2
 *       B1 -> A1 -> A2
 *
 *   Number of ways:
 *
 *       C(3, 2) = 3
 *
 * Example - Multiple Matching Partners:
 *   S = "aaaa"
 *
 *   Case 1: Match positions (1, 2).
 *
 *       Remove (1, 2), then (3, 4).
 *       Remove (3, 4), then (1, 2).
 *
 *       Contribution = 1 * 1 * C(2, 1) = 2
 *
 *   Case 2: Match positions (1, 4).
 *
 *       Remove (2, 3), then (1, 4).
 *
 *       Contribution = 1 * 1 * C(2, 2) = 1
 *
 *   Final answer:
 *
 *       dp[1][4] = 2 + 1 = 3
 *
 * Binomial Coefficient Precomputation:
 *   Since N <= 500 and every operation removes two
 *   characters, at most 250 operations are required.
 *
 *   Precompute C[n][k] using Pascal's Triangle.
 *
 *   Base cases:
 *
 *       C[n][0] = C[n][n] = 1
 *
 *   Recurrence:
 *
 *       C[n][k] = C[n - 1][k - 1] + C[n - 1][k]
 *
 *   All values are stored modulo MOD.
 *
 *   Precomputation allows each binomial coefficient
 *   to be retrieved in O(1) during DP transitions.
 *
 *   No factorials or modular inverses are required.
 *
 * Parity Optimization:
 *   Each operation removes exactly two characters.
 *
 *   Therefore:
 *     - Odd-length strings cannot be fully removed.
 *     - Only even-length intervals need to be processed.
 *     - The inner interval [l + 1, k - 1] must have
 *       an even number of characters.
 *
 *   Consequently:
 *
 *       k - l - 1 must be even.
 *
 *   Valid candidate positions:
 *
 *       k = l + 1, l + 3, l + 5, ...
 *
 *   This allows both the interval length and matching
 *   position loops to advance by 2.
 *
 * DP Traversal Order:
 *
 *   for len = 2 to N, step 2:
 *       for l = 1 to N - len + 1:
 *           r = l + len - 1
 *
 *           for k = l + 1 to r, step 2:
 *               process valid matching partners
 *
 *   Both subintervals [l + 1, k - 1] and [k + 1, r]
 *   are strictly shorter than [l, r].
 *
 *   Increasing-length traversal guarantees that all
 *   required DP dependencies are already computed.
 *
 * Modular Arithmetic and Overflow Prevention:
 *   Apply the modulo after every multiplication and
 *   accumulation to avoid integer overflow.
 *
 *       ways = dp[l + 1][k - 1] * dp[k + 1][r] % MOD;
 *       ways = ways * C[p + q][p] % MOD;
 *
 *       dp[l][r] = (dp[l][r] + ways) % MOD;
 *
 * Final Answer:
 *
 *       dp[1][N]
 *
 * Complexity Analysis:
 *   Let N = length of the input string (N <= 500).
 *
 *   Pascal's Triangle:
 *       Time:  O(N^2)
 *       Space: O(N^2)
 *
 *   Range DP:
 *       Number of interval states: O(N^2)
 *       Matching partners per state: O(N)
 *       Binomial coefficient lookup: O(1)
 *       Work per transition: O(1)
 *
 *   Overall Time Complexity: O(N^3)
 *
 *   Overall Space Complexity: O(N^2)
 *
 *   Parity optimization significantly reduces the
 *   number of transition attempts in practice.
 *
 * Notes:
 *   - The DP table uses 1-based indexing.
 *   - The input string uses 0-based indexing.
 *   - Compare S[l - 1] and S[k - 1].
 *   - Empty intervals must be initialized to 1, not 0.
 *   - Odd-length intervals remain initialized to 0.
 *   - Independent subproblems require an additional
 *     interleaving factor when counting operation orders.
 *   - Fixed endpoint pairing prevents double counting.
 *
 * Status: Accepted (AC)
 */

vector<vector<ll>> C(252, vector<ll>(252, 0)); // precompute using Pascal Triangle
void precompute(){
    for(ll i = 0; i <= 250; i++){
        C[i][0] = C[i][i] = 1;
        for(ll j = 1; j < i; j++){
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
        }
    }
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s; cin >> s;
    ll n = s.size();

    // Define dp[l][r] as the number of ways to empty an interval [l, r]
    // Observation: what character can s[l] match to be deleted together
    // -> must be a position k where s[l] = s[k]
    // -> to empty an interval [l, r] -> interval [l, k] and [k + 1, r] must be empty

    // Operations to delete [l, k]: (k - l + 1) / 2 (k - l + 1 must be divisible by 2 to ensure the interval ends up empty) (Name this as Group A)
    // *Note: [l + 1, k - 1] must be deleted first, then comes s[l] and s[k]

    // Operations to delete [k + 1, r]: (r - k) / 2 (r - k also must be divisble by 2) (Name this as Group B)

    // However, the operations in group B can be interleaved with those of group A
    // For example, s = abbacc
    // A1: delete bb | A2: delete aa | B1: delete CC
    // A2 must always happen after A1: A1 A2
    // -> there are 3 positions that we can fit B1 in -> 3C1 ways
    // Assuming that Group A costs p operations and Group B costs q operations -> ways: qC(p + q) = pC(p + q)
    // p = (k - l + 1) / 2 | q = (r - k) / 2 -> p + q = (r - l + 1) / 2
    // -> final formula: dp[l][r] = dp[l + 1][k - 1] * dp[k + 1][r] * (k - l + 1) / 2 C (r - l + 1) / 2
    // We could write a precompute function to pre-calculate the Combinatorics with n not exceeding 250 (as (r - l + 1) / 2 <= 500 / 2 = 250)

    if(n % 2 != 0){ // Edge case, terminate early
        cout << 0;
        return 0;
    }

    precompute();
    vector<vector<ll>> dp(502, vector<ll>(502, 0)); // dp[k][k] = 0 as we cannot erase a single character
    // Generalized Base Case
    for(ll i = 1; i <= n + 1; i++) dp[i][i - 1] = 1; // one way to delete invalid (empty string): doing nothing
    // This initialization help process the case such as aa dp[1][2] = dp[2][1] * dp[3][2] * 1C1 = 1

    // Bottom-up DP
    for(ll len = 2; len <= n; len+=2){ // all intervals with odd length cannot be empty
        for(ll l = 1; l + len - 1 <= n; l++){
            // As (k - l + 1) is divisble by 2 -> k = l - 1 = l + 1 (mod 2)
            ll r = l + len - 1;
            for(ll k = l + 1; k <= r; k += 2){ // start from l + 1 as dp[l][l] = 0
                if(s[l - 1] == s[k - 1]){
                    ll p = (k - l + 1) / 2;
                    ll q = (r - k) / 2;
                    dp[l][r] += dp[l + 1][k - 1] * dp[k + 1][r] % MOD * C[p + q][p] % MOD;
                    dp[l][r] %= MOD;
                }
            }
        }
    }
    cout << dp[1][n];
}

