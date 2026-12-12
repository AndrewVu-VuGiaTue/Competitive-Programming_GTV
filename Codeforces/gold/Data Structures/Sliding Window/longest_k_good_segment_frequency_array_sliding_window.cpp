#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 998244353;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
using pll = pair<ll,ll>;
using pld = pair<ld, ll>;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
const ll six = 1e6;
/*
 * Problem: Longest k-Good Segment
 * Platform: Codeforces
 * Problem ID: 616D
 * Link: https://codeforces.com/contest/616/problem/D
 *
 * Topics:
 *   - Two Pointers
 *   - Sliding Window
 *   - Variable-size Sliding Window
 *   - Frequency Array
 *   - Incremental Counter
 *   - Distinct Elements
 *   - Monotonicity
 *   - Longest Valid Subarray
 *
 * Approach: Variable-size Sliding Window + Frequency Array
 *   - Maintain a half-open sliding window [l, r)
 *     containing at most k distinct elements.
 *   - Use a frequency array freq[x] to store the number
 *     of occurrences of x in the current window.
 *   - Maintain cur as the number of distinct elements
 *     currently present in the window.
 *
 *   - Expand the right pointer while inserting the next
 *     element does not violate the distinct-count constraint:
 *
 *         cur + (freq[a[r]] == 0) <= k
 *
 *   - When inserting a new element:
 *
 *         cur += (freq[a[r]] == 0);
 *         freq[a[r]]++;
 *         r++;
 *
 *   - Increase cur only when the frequency transitions
 *     from 0 to 1.
 *
 *   - Update the longest valid window:
 *
 *         if(r - l > mx){
 *             mx = r - l;
 *             ans = {l, r - 1};
 *         }
 *
 *   - Shrink the window from the left:
 *
 *         freq[a[l]]--;
 *         cur -= (freq[a[l]] == 0);
 *
 *   - Decrease cur only when the frequency transitions
 *     from 1 to 0.
 *
 * Key Observations:
 *   - The bounded value domain allows direct indexing
 *     instead of using a frequency map.
 *   - Boolean expressions evaluate to either 0 or 1,
 *     allowing concise incremental counter updates.
 *   - Check the validity of the window after a hypothetical
 *     insertion rather than checking its current state.
 *   - Removing an element cannot increase the number
 *     of distinct elements.
 *   - The maximum feasible right endpoint is monotonic
 *     as the left endpoint moves forward.
 *   - Both pointers move only forward, and each element
 *     is inserted and removed exactly once.
 *   - The half-open interval [l, r) has length r - l,
 *     with inclusive endpoints l and r - 1.
 *   - Maintaining an explicit distinct counter eliminates
 *     the logarithmic overhead of a frequency map.
 *
 * Invariants:
 *   - freq[x] equals the number of occurrences of x
 *     in the current window [l, r).
 *   - cur equals the number of values with positive frequency.
 *   - cur <= k.
 *
 * Time Complexity: O(N + V)
 *   - Frequency array initialization: O(V).
 *   - Two pointers traversal: O(N).
 *   - Frequency updates: O(1).
 *   - Distinct count updates: O(1).
 *   - V denotes the size of the bounded value domain.
 *
 * Auxiliary Space Complexity: O(V)
 *   - Frequency array requires O(V) space.
 *   - Pointers and counters require O(1) additional space.
 *   - Excludes the input array.
 *
 * Optimization Progression:
 *   - Binary Search + Fixed-size Sliding Window + Map:
 *       O(N log^2 N) time, O(N) auxiliary space.
 *
 *   - Variable-size Sliding Window + Frequency Map:
 *       O(N log(K + 1)) time, O(K) auxiliary space.
 *
 *   - Variable-size Sliding Window + Frequency Array:
 *       O(N + V) time, O(V) auxiliary space.
 *
 * Related Problems:
 *   - CSES 1141 - Playlist.
 *   - CSES 2428 - Subarray Distinct Values.
 */


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vector<ll> a(n + 1);
    for(ll i = 1; i <= n; i++) cin >> a[i];

    // Sliding Window + Frequency Array
    vector<ll> freq(MAX_N, 0);
    ll cur = 0; // current different elements
    pll ans = {1, 1};
    ll mx = 1;

    ll r = 1;
    for(ll l = 1; l <= n; l++){
        while(r <= n && cur + (freq[a[r]] == 0) <= k){
            cur += freq[a[r]] == 0;
            freq[a[r]]++;
            r++;
        }

        // Update mx
        if(r - l > mx){
            ans = {l, r - 1};
            mx = r - l;
        }

        // Shrinking window from left end point
        freq[a[l]]--;
        cur -= freq[a[l]] == 0; // as a[l] is a distinct element
    }
    cout << ans.first << " " << ans.second;
}