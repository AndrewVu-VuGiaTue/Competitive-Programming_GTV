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
 * Problem: Mex Min
 * Contest: AtCoder Beginner Contest 194
 * Problem ID: ABC194 E
 * Link: https://atcoder.jp/contests/abc194/tasks/abc194_e
 *
 * Version 1: Sliding Window + Ordered Set
 *
 * Topics:
 *   - Fixed-Size Sliding Window
 *   - Ordered Set
 *   - Frequency Array
 *   - Minimum Excluded Value (MEX)
 *   - Sentinel Technique
 *   - Online Processing
 *
 * Data Structures:
 *   - freq[x]: frequency of value x in the current window.
 *   - set<ll> s: stores all values in [0, N] that are
 *     currently missing from the window.
 *
 * Key Observations:
 *   - MEX is the smallest non-negative integer that
 *     does not appear in a sequence.
 *   - Since std::set maintains elements in sorted order,
 *     the MEX of the current window is *s.begin().
 *   - A value should be inserted back into the set only
 *     when its frequency decreases to zero.
 *   - Although 0 <= a[i] < N, the MEX can be equal to N.
 *     Therefore, N is included as a sentinel value
 *     to ensure that the set is never empty.
 *
 * Approach:
 *   - Initialize an ordered set containing [0, N].
 *   - Initialize a frequency array with zeros.
 *   - Process the first window of size M:
 *       + Remove each incoming value from the set.
 *       + Increment its frequency.
 *   - Slide the window from left to right:
 *       1. Query the MEX of the current window.
 *       2. Update the global minimum MEX.
 *       3. Remove the incoming value from the set
 *          and increment its frequency.
 *       4. Decrement the frequency of the outgoing value.
 *       5. If its frequency becomes zero, insert it
 *          back into the ordered set.
 *   - Process the final window after the main traversal.
 *
 * Invariant:
 *   - The ordered set contains exactly the values
 *     in [0, N] that are absent from the current window.
 *   - Therefore, *s.begin() always returns its MEX.
 *   - Every window of size M is evaluated exactly once.
 *
 * Implementation Notes:
 *   - Frequency tracking prevents incorrect insertion
 *     when duplicate values remain inside the window.
 *   - The sentinel N guarantees safe MEX queries.
 *   - The final MEX query is necessary because the
 *     answer is updated before shifting each window.
 *   - Explicitly processing the final window also
 *     handles the edge case M == N.
 *
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 */



int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m; cin >> n >> m;
    vector<ll> a(n);
    for(auto &x : a) cin >> x; 

    // Observation: 0 <= a[i] < n (constraint from problem)
    // Use a set with a value in [0, n - 1] to easily query the mex (s.begin()) in the window
    // We also maintain a frequency array to determine whether the value currently exists in the window

    // Build the set
    set<ll> s;
    for(ll i = 0; i <= n; i++) s.insert(i); // add sentinel value n to ensure set is never empty
    vector<ll> freq(n, 0);
    
    ll ans = INT_MAX;
    for(ll i = 0; i < n; i++){
        // Specific processing the first window
        if(i < m){
            s.erase(a[i]);
            freq[a[i]]++;
        }
        // Start updating the answer
        if(i >= m){
            ans = min(ans, *s.begin());
            s.erase(a[i]);
            freq[a[i]]++;

            // Remove the outdated from the window
            freq[a[i - m]]--;
            // There is no current value a[i - m] existing in the window 
            // -> inserting a new one to prevent miscounting
            if(freq[a[i - m]] == 0) s.insert(a[i - m]);
        }
    }
    ans = min(ans, *s.begin()); // process for the last window
    cout << ans;
}

