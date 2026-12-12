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
 * Problem: Subarray Distinct Values
 * Platform: CSES Problem Set
 * Category: Sorting and Searching
 * Problem ID: 2428
 * Link: https://cses.fi/problemset/task/2428/
 *
 * Topics:
 *   - Two Pointers
 *   - Sliding Window
 *   - Variable-size Sliding Window
 *   - Frequency Map
 *   - Incremental Counter
 *   - Distinct Elements
 *   - Counting Valid Subarrays
 *   - Contribution Technique
 *   - Monotonicity
 *
 * Approach: Sliding Window + Frequency Map + Distinct Counter
 *   - Maintain a half-open sliding window [l, r)
 *     containing at most k distinct elements.
 *   - Use a frequency map freq[x] to maintain the number
 *     of occurrences of x in the current window.
 *   - Maintain cnt as the number of distinct elements
 *     currently present in the window.
 *
 *   - Expand the right pointer whenever the incoming
 *     element already exists or cnt is smaller than k:
 *
 *         freq[a[r]] != 0 || cnt < k
 *
 *   - Update the frequency and distinct counter:
 *
 *         cnt += (freq[a[r]] == 0);
 *         freq[a[r]]++;
 *         r++;
 *
 *   - For each left endpoint l, find the maximum valid
 *     right endpoint r.
 *
 *   - Every subarray starting at l and ending before r
 *     is also valid:
 *
 *         [l, l], [l, l + 1], ..., [l, r - 1]
 *
 *   - Therefore, the contribution of left endpoint l is:
 *
 *         ans += r - l;
 *
 *   - Shrink the window from the left by decrementing
 *     the frequency of a[l].
 *   - Decrease cnt and erase the key whenever its
 *     frequency becomes zero.
 *
 * Key Observations:
 *   - Removing elements from a valid subarray cannot
 *     increase its number of distinct elements.
 *   - All prefixes of the current valid window are valid.
 *   - Instead of enumerating individual subarrays,
 *     calculate their contribution in O(1).
 *   - Every subarray has exactly one left endpoint,
 *     ensuring that no subarray is counted twice.
 *   - Both pointers move only forward.
 *   - Increase cnt only on a frequency transition 0 -> 1.
 *   - Decrease cnt only on a frequency transition 1 -> 0.
 *   - The value domain is too large for direct indexing,
 *     so a frequency map is used instead of a raw array.
 *   - Use long long for ans because the maximum number
 *     of subarrays is N * (N + 1) / 2.
 *
 * Invariants:
 *   - freq[x] represents the frequency of x in [l, r).
 *   - cnt equals the number of keys with positive frequency.
 *   - cnt <= k.
 *   - ans accumulates the contribution of each processed
 *     left endpoint.
 *
 * Time Complexity: O(N log(K + 1))
 *   - Both pointers advance at most N times.
 *   - Total number of map operations: O(N).
 *   - Each map operation: O(log(K + 1)).
 *   - Contribution calculation: O(1) per left endpoint.
 *
 * Auxiliary Space Complexity: O(K)
 *   - At most K positive-frequency keys are maintained.
 *   - operator[] may create one additional zero-frequency key.
 *   - Excludes the input array.
 *
 * Alternative Approaches:
 *   - Sliding Window + Unordered Map:
 *       Expected O(N) time, O(K) auxiliary space.
 *   - Coordinate Compression + Frequency Array:
 *       O(N log N) time, O(N) auxiliary space.
 *
 * Related Problems:
 *   - CSES 1141 - Playlist.
 *   - Codeforces 616D - Longest k-Good Segment.
 *
 * Generalization:
 *   - Count subarrays with exactly K distinct elements:
 *
 *       Exactly(K) = AtMost(K) - AtMost(K - 1).
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // Sliding Window + Frequency Map
    map<ll, ll> freq;
    ll cnt = 0; // current number of distinct elements
    ll r = 0;
    ll ans = 0; // number of satisfied subarrays
    for(ll l = 0; l < n; l++){
        while(r < n && (freq[a[r]] != 0 || cnt < k)){
            cnt += freq[a[r]] == 0;
            freq[a[r]]++;
            r++;
        }

        // The window expands from l, l to l, r - 1 -> contribution = r - l
        ans += r - l;

        // Shrinking window
        freq[a[l]]--;
        if(freq[a[l]] == 0){
            freq.erase(a[l]);
            cnt -= 1;
        }
    }
    cout << ans;
}