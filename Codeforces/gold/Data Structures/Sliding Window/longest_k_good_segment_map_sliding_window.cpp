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
 *   - Frequency Map
 *   - Distinct Elements
 *   - Monotonicity
 *   - Longest Valid Subarray
 *
 * Approach: Variable-size Sliding Window + Frequency Map
 *   - Maintain a half-open sliding window [l, r)
 *     containing at most k distinct elements.
 *   - Use a frequency map to store the occurrence count
 *     of each element currently present in the window.
 *   - The number of keys in the map represents the
 *     number of distinct elements in the current window.
 *
 *   - Expand the right pointer whenever:
 *
 *       1. The incoming element already exists in the map.
 *       2. The current number of distinct elements is
 *          strictly smaller than k.
 *
 *     Expansion condition:
 *
 *         mp.count(a[r]) || mp.size() < k
 *
 *   - For each left endpoint l, expand r as far as possible
 *     while maintaining the validity invariant.
 *   - Update the longest valid window:
 *
 *         if(r - l > mx){
 *             mx = r - l;
 *             ans = {l, r - 1};
 *         }
 *
 *   - Shrink the window from the left by decrementing
 *     the frequency of a[l].
 *   - Erase the key whenever its frequency becomes zero.
 *   - Continue expanding from the current right pointer
 *     without restarting the window.
 *
 * Key Observations:
 *   - Adding an existing element does not increase
 *     the number of distinct elements.
 *   - Removing an element cannot increase the number
 *     of distinct elements.
 *   - The maximum feasible right endpoint is monotonic
 *     as the left endpoint moves forward.
 *   - Therefore, both pointers only move forward,
 *     eliminating the need for binary search on length.
 *   - Since the window is represented by [l, r),
 *     its length is r - l and its inclusive endpoints
 *     are l and r - 1.
 *   - The frequency map never contains more than k keys.
 *
 * Time Complexity: O(N log(K + 1))
 *   - Both pointers advance at most N times.
 *   - Each element is inserted and removed once.
 *   - Each map operation costs O(log(K + 1)).
 *   - Total number of map operations: O(N).
 *
 * Auxiliary Space Complexity: O(K)
 *   - The frequency map stores at most K distinct keys.
 *   - Excludes the input array.
 *
 * Alternative Approaches:
 *   - Binary Search + Fixed-size Sliding Window + Map:
 *       O(N log^2 N) time, O(N) auxiliary space.
 *   - Sliding Window + Unordered Map:
 *       Expected O(N) time, O(K) auxiliary space.
 *   - Sliding Window + Frequency Array:
 *       O(N + V) time, O(V) auxiliary space,
 *       where V is the bounded value-domain size.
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

    // Update max Size of Sliding Window on the go + map frequency
    ll mx = 1;
    map<ll, ll> mp;
    pll ans = {1, 1}; // store the left, right end points

    ll r = 1;
    for(ll l = 1; l <= n; l++){
        while(r <= n && (mp.count(a[r]) || (ll)mp.size() < k)){
            mp[a[r]]++;
            r++;
        }
        
        // Update a large window
        if(r - l > mx){
            mx = r - l;
            ans = {l, r - 1};
        }

        // Shirnking window from the left
        mp[a[l]]--;
        if(mp[a[l]] == 0)mp.erase(a[l]);
    }
    cout << ans.first << " " << ans.second;
}