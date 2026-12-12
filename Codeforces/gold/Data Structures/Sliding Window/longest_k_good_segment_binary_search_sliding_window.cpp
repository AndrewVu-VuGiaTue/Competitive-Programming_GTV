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
 *   - Binary Search on Answer
 *   - Last True
 *   - Monotonicity
 *   - Two Pointers
 *   - Fixed-size Sliding Window
 *   - Frequency Map
 *   - Distinct Elements
 *
 * Approach: Binary Search + Sliding Window + Frequency Map
 *   - Binary search on the maximum valid subarray length.
 *   - Define check(x) as whether there exists a subarray
 *     of length x containing at most k distinct elements.
 *
 *   - Monotonicity:
 *       If check(x) is true, check(y) must also be true
 *       for every 1 <= y <= x.
 *       Removing elements from a valid subarray cannot
 *       increase the number of distinct elements.
 *
 *   - Use the last_true binary search template to find
 *     the maximum feasible subarray length.
 *   - For each check(x), maintain a fixed-size sliding
 *     window using two pointers and a frequency map.
 *   - Store the frequency of every distinct element
 *     currently present in the window.
 *   - Remove a key from the map whenever its frequency
 *     becomes zero.
 *   - A window is valid when:
 *
 *         r - l == x && mp.size() <= k
 *
 *   - Since the current window is represented by the
 *     half-open interval [l, r), store the inclusive
 *     endpoints as:
 *
 *         ans = {l, r - 1}.
 *
 * Key Observations:
 *   - Feasibility is monotonic with respect to the
 *     subarray length, enabling binary search.
 *   - Both pointers move only forward during check(x).
 *   - A frequency map is required instead of a set
 *     because duplicate elements are allowed.
 *   - The number of keys in the frequency map equals
 *     the number of distinct elements in the window.
 *   - Erase keys with zero frequency to maintain
 *     the distinct-count invariant.
 *
 * Time Complexity: O(N log^2 N)
 *   - One feasibility check: O(N log N).
 *   - Binary search iterations: O(log N).
 *   - Each map operation: O(log N).
 *
 * Auxiliary Space Complexity: O(N)
 *   - Frequency map may store up to N distinct elements.
 *   - Excludes the input array.
 *
 * Alternative Approaches:
 *   - Binary Search + Sliding Window + Frequency Array:
 *       O(N log N) time.
 *   - Variable-size Sliding Window + Frequency Map:
 *       O(N log(K + 1)) time.
 *   - Variable-size Sliding Window + Frequency Array:
 *       O(N) time with a bounded value domain.
 *
 * Related Problem:
 *   - CSES 1141 - Playlist.
 *   - Generalizes the uniqueness constraint to allow
 *     at most k distinct elements in the current window.
 */


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vector<ll> a(n + 1);
    for(ll i = 1; i <= n; i++) cin >> a[i];

    // last_true (binary search) for the longest length
    // If an interval with length k is satisfied -> a smaller interval must also be satisfied
    // -> monotonicity
    pll ans ={1, 1}; // use to store the left and right end points + {1, 1} to handle edge case = 1
    auto check = [&](ll x){
        // Construct a window of length x
        // Use a map to store the length of the current window
        map<ll, ll> mp;
        ll r = 1;
        for(ll l = 1; l <= n; l++){
            // changes when increasing left end point
            if(l > 1){
                mp[a[l - 1]]--;
                if(mp[a[l - 1]] <= 0) mp.erase(a[l - 1]);
            }

            while(r <= n && r <= l + x - 1){
                mp[a[r]]++;
                r++;
            }
            // Check if a valid window
            if((ll)mp.size() <= k && r - l == x){
                ans = {l, r - 1};
                return true;
            }
        }
        return false;
    }

    auto last_true = [&](ll lo, ll hi){
        while(lo < hi){
            ll mid = lo + (hi - lo + 1) / 2;
            if(check(mid)) lo = mid;
            else hi = mid - 1;
        }
        return lo;
    }

    last_true(1, n);
    cout << ans.first << " " << ans.second;
}