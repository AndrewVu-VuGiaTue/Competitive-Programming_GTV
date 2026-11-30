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
 * Problem: Maximum Product
 * Platform: Codeforces Gym
 * Contest ID: 100886
 * Problem: G
 * Link: https://codeforces.com/gym/100886/problem/G
 *
 * Approach: Greedy Optimization with Digit Candidate Enumeration
 *
 * Topics:
 *   - Digit DP Optimization
 *   - Greedy Algorithm
 *   - Candidate Enumeration
 *   - Search Space Reduction
 *   - Prefix Traversal
 *   - Digit Product Maximization
 *   - Upper / Lower Bound Handling
 *
 * Objective:
 *   Find an integer X in the interval [L, R] such that
 *   the product of its digits is maximized.
 *
 * Key Observations:
 *   - Instead of explicitly maintaining the standard
 *     Digit DP state:
 *
 *       dp[pos][lower_tight][upper_tight][started]
 *
 *     exploit the structure of digit multiplication
 *     to eliminate the entire DP table.
 *
 *   - Once the constructed prefix becomes strictly
 *     smaller than the prefix of R, the remaining digits
 *     are no longer restricted by the upper bound.
 *
 *   - Since 9 is the largest possible decimal digit,
 *     setting every remaining digit to 9 maximizes
 *     the suffix contribution.
 *
 *   - At the first position where the constructed number
 *     differs from R, choosing digit[R][pos] - 1 gives
 *     the largest possible digit below the upper bound.
 *
 * Candidate Construction:
 *   For each position pos in the decimal representation of R:
 *
 *     1. Preserve all digits before pos.
 *     2. Decrease the digit at pos by 1.
 *     3. Replace every subsequent digit with 9.
 *     4. Convert the candidate string into an integer.
 *     5. Discard the candidate if it is smaller than L.
 *     6. Calculate its digit product and update the answer.
 *
 *   Also consider R itself as an initial candidate.
 *
 * Example:
 *   R = 283
 *
 *     Candidate    Digit Product
 *     ---------    -------------
 *        199            81
 *        279           126
 *        282            32
 *        283            48
 *
 *   Optimal answer: 279, provided that L <= 279.
 *
 * Proof of Correctness:
 *   - Consider any integer X in [L, R], where X != R.
 *
 *   - Let pos be the first position where X differs from R,
 *     after padding X with leading zeros if necessary.
 *
 *   - Since X < R, its digit at pos must be smaller
 *     than the corresponding digit of R.
 *
 *   - Construct Y by preserving the prefix of R,
 *     decreasing its digit at pos by 1, and replacing
 *     the entire remaining suffix with 9.
 *
 *   - By construction:
 *
 *         L <= X <= Y < R
 *
 *   - For numbers of equal actual length, every digit
 *     of Y is at least the corresponding digit of X.
 *
 *   - If X has fewer digits than R, the candidate obtained
 *     by decreasing the first digit also dominates X
 *     in digit product, after removing leading zeros.
 *
 *   - Therefore:
 *
 *         product(Y) >= product(X)
 *
 *   - Every feasible number is dominated by at least
 *     one enumerated candidate or is R itself.
 *
 *   - Consequently, checking only these candidates
 *     is sufficient to obtain a globally optimal answer.
 *
 * Lower Bound Handling:
 *   - No explicit lower_tight state is necessary.
 *   - Each constructed candidate is the largest integer
 *     in its corresponding prefix branch.
 *   - If that candidate is smaller than L, every number
 *     in the same branch is also smaller than L.
 *   - Therefore, the entire branch can be safely discarded.
 *
 * Edge Cases:
 *   - Skip positions containing digit 0 because decreasing
 *     zero would produce an invalid decimal digit.
 *
 *   - Leading zeros are automatically removed by stoll().
 *     For example:
 *
 *         "099" -> 99 -> product = 81
 *
 *   - Internal zeros must contribute zero to the product.
 *   - Initialize the answer with R to handle intervals
 *     containing only one number or no better candidate.
 *   - Any optimal integer may be returned in case of ties.
 *
 * Complexity Analysis:
 *   Let N = number of digits in R.
 *
 *   - Number of candidates: O(N)
 *   - Copy candidate string: O(N)
 *   - Construct optimal suffix: O(N)
 *   - String-to-integer conversion: O(N)
 *   - Calculate digit product: O(N)
 *   - Update optimal answer: O(1)
 *
 *   Time Complexity: O(N^2)
 *                    O(log^2 R)
 *
 *   Space Complexity: O(N)
 *                     O(log R)
 *
 *   No DP table, recursion, or memoization is required.
 *
 * Relationship with Digit DP:
 *   - Standard Digit DP explores the unrestricted suffix
 *     through recursive transitions after tight becomes 0.
 *
 *   - This approach replaces the entire unrestricted
 *     subtree with its greedy optimal solution.
 *
 *   - Only the upper-bound prefix and its first deviation
 *     positions need to be considered.
 *
 * Notes:
 *   - A 64-bit signed integer is sufficient under the
 *     given constraints (1 <= L <= R <= 10^18).
 *   - At most N + 1 candidates need to be evaluated.
 *   - Return the optimal integer itself, not its digit product.
 */


 
// Calculate the product of every digits in the number x
ll product(ll x){ // O(L) with L as the length of the number x
    if(x == 0) return 0; // Edge case
    ll res = 1;
    while(x > 0){
        res *= x % 10;
        x /= 10;
    }
    return res;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll l, r; cin >> l >> r;

    string s = to_string(r); // represent the upper bound of the interval in the string form
    ll n = s.size();

    // Approach: Instead of using explicit standard digit dp[pos][lower_tight][upper_tight][started], we use Greedy Optimization approach for Digit DP
    // As we know, the maximum contribution a digit could contribute to a product is 9 (Greedy)
    // For example, take x = 369. We could represent x in the form of abc
    // If a has not reached its upper bound -> we want to maximize it -> take 2 -> all latter digits could be chosen arbitrarily -> maximize: 299
    // If a has reached its upper bound and b has not reached its upper bound -> maximize: 359 (the last digit could be chosen arbitrarily)
    // If a and b have reached their upper bound -> the same go with c (two cases: 368 or 369 ~ itself)

    ll ans = r; // start considering r first (itself case)
    ll prod = product(r);
    for(ll pos = 0; pos < n; pos++){
        if(s[pos] == '0') continue; // skip the digit 0 as 0-- = -1 -> is not a valid digit

        string candidate = s;
        candidate[pos]--; // decrease 1 to turn the current digit into the maximum contribution but has not reached its upper bound yet

        // turn the suffix into 9 digit
        for(ll j = pos + 1; j < n; j++) candidate[j] = '9';

        ll cur = stoll(candidate); // current number taken into consideration
        if(cur < l) continue; // check to if the number is in the interval or not

        ll cur_prod = product(cur);
        if(cur_prod > prod){
            prod = cur_prod;
            ans = cur;
        }
    }
    cout << ans;
}

