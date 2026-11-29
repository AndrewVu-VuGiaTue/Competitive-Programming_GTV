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
 * Problem: Odometer
 * Contest: USACO 2014 US Open - Silver
 * Problem 3
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=435
 *
 * Topics:
 *   - Dynamic Programming
 *   - Digit DP
 *   - Top-down DP / Memoization
 *   - State Compression
 *   - Inclusion-Exclusion Principle
 *   - Prefix Counting
 *   - Leading Zero Handling
 *   - Balance Tracking / Index Offset
 *
 * Approach:
 *   - Define F(N) as the number of interesting integers in [1, N].
 *   - Transform the range query [X, Y] into F(Y) - F(X - 1).
 *   - Instead of tracking the frequency of all 10 digits,
 *     fix a target digit and track the balance between the
 *     number of target and non-target digits.
 *
 * DP State:
 *   dp[pos][balance + OFFSET][tight][started]
 *
 *   - pos: Current digit position.
 *   - balance: Count of target digits minus non-target digits.
 *   - tight: Whether the current prefix equals the upper bound's prefix.
 *   - started: Whether a non-leading-zero digit has been encountered.
 *
 * Key Observations:
 *   - A number is interesting if at least one digit occupies
 *     at least half of its total digits.
 *
 *       a >= (a + b) / 2
 *       => a >= b
 *       => balance = a - b >= 0
 *
 *   - Leading zeros must not contribute to the balance.
 *   - Negative balance values are mapped to non-negative
 *     array indices using an offset.
 *   - Different prefixes with identical DP states share
 *     the same number of valid suffix completions.
 *
 * Inclusion-Exclusion:
 *   - Enumerating all 10 target digits may count some numbers twice.
 *   - At most two distinct digits can each occupy at least half
 *     of the total digits.
 *   - If two digits satisfy the condition simultaneously,
 *     they must occur equally often and no other digit may appear.
 *   - Enumerate all 45 unordered pairs of distinct digits,
 *     restrict transitions to those two digits (excluding leading
 *     zeros), and subtract completions with balance == 0.
 *
 *   F(N) = Sum of single-target counts
 *        - Sum of double-target counts
 *
 * Complexity:
 *   Let L = number of digits in N.
 *   Let D = number of possible digits (D = 10).
 *
 *   - Number of DP states: O(L^2)
 *   - Transitions per state: O(D)
 *   - Single DP run: O(D * L^2)
 *   - Normal counting: O(D^2 * L^2)
 *   - Double counting: O(D^3 * L^2)
 *
 *   Time Complexity: O(D^3 * L^2)
 *                    O(log^2 Y) for constant D = 10
 *
 *   Space Complexity: O(L^2)
 *                     O(log^2 Y)
 *
 * Status: Accepted (AC)
 */


 
// 4 states of dp: dp[pos][balance][tight][started]
// pos: indicate the current position of the number

// balance: indicate the difference between a and b (a - b),
// where a is the number of digits similar to target (the desired number from 0 -> 9  that we want to be the same for at least haft of the digits)
// and b is the number of digits different from target
// Proof: a number is valid if a >= (a + b) / 2 -> a >= b -> (a - b) >= 0

// tight: carry only two states: 0 and 1
// 0 means that the next digit is not limited by an upper bound, while 1 means that the next digit is limited by an upperbound
// For example: take N = 369. We represent the number in the form of abc
// If a = 0, 1, 2 -> we don't care about the latter number, as any number could be chosen to form a valid number < N
// If a = 3 -> the next digit is limited by an upper bound of 6. Exceeding 6 means that the number is larger than N (unsatisfied)

// started: carry only two states: 0 and 1
// 0 means that the current position starting with leading zero. 1 means that the position has already reached a digit that is different from 0 (escaping leading 0 state)
ll dp[22][41][2][2]; // dp in this problem only carries certain states we are interested in to contribute to the answer. Not all solutions are contained in dp
string s; // a string to represent the upperbound X

ll dfs(ll pos, ll balance, ll tight, ll started, ll a, ll b){ // b is used when handling double counting case. b = -1 (normal counting) and b != -1 (handling double counting)
    // Base case
    if(pos == (ll)s.size()){
        if(!started) return 0; // all the digits are 0
        if(b == -1) return balance >= 0; // normal counting
        return balance == 0; // double counting
    }
    // Memoization - update the state of dp directly
    ll &res = dp[pos][balance + 20][tight][started]; // offset + 20 to prevent negative index
    if(res != -1) return res; // all the states have been processed to reach the solution
    res = 0; // start processing

    ll limit = tight ? s[pos] - '0' : 9;  // Determine the upper bound of the current digit
    
    for(ll d = 0; d <= limit; d++){
        ll next_tight = tight && (d == s[pos] - '0'); // the next digit is limited only when the current is limited
        ll next_started = started || (d != 0); // the next digit is still in leading 0 state only when the current is in

        if(b != -1 && next_started && d != a && d != b) continue; //restrict digits in the double counting case

        ll next_balance = balance; // update balance, except leading 0
        if(next_started) next_balance += (d == a ? 1 : -1); // this formula accounts both for normal counting and double counting case
        res += dfs(pos + 1, next_balance, next_tight, next_started, a, b);
    }
    return res;
}

// Number of satisfied numbers from 1 to x
ll F(ll x){
    ll cnt = 0;
    s = to_string(x);
    // instead of enumerating all states of the position from 0 -> 9 dp[pos1][pos2]... (there would be to many states to handle)
    // we choose a desired number appearing at least half of the digits -> denote as "target"
    for(ll target = 0; target <= 9; target++){
        memset(dp, -1, sizeof(dp)); //reset all dp states each time we switch to a new target
        
        // pos = 0 (haven't processed any digit yet)
        // balance = 0 (haven't counted any digit yet)
        // tight = 1 (upper bound for the first digit)
        // started = 0 (all starting with leading 0)
        // b = -1 (normal counting)
        cnt += dfs(0, 0, 1, 0, target, -1);
    }

    // we also need to take double counting case into consideration
    // For example: 1122 will be counted twice with 11 and 22
    // Stronger observation: There cannot be three different numbers occupying at least half of the digits
    // Proof: cnt(a) >= L / 2 (L is the number of digits), cnt(b) >= L / 2;
    // -> cnt(a) + cnt(b) >= L. However, there only L total digits -> cnt(a) = cnt(b) = L / 2
    // -> that number could contain only these two digits. For example: 1212 or 1122. 11223 is not a valid one
    for(ll a = 0; a <= 9; a++){
        for(ll b = a + 1; b <= 9; b++){
            memset(dp, -1, sizeof(dp)); // reset all dp states to count number of numbers suffering double counting
            cnt -= dfs(0, 0, 1, 0, a, b);
        }
    }
    return cnt;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("odometer.in", "r", stdin);
    freopen("odometer.out", "w", stdout);
    ll x, y; cin >> x >> y;
    // Define a function F(X), which is the number of valid numbers in the interval [1, X]
    ll ans = F(y) - F(x - 1);
    cout << ans;
}

