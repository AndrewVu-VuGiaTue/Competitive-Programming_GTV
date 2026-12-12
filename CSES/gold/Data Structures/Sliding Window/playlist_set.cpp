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
 * Problem: Playlist
 * Platform: CSES Problem Set
 * Category: Sorting and Searching
 * Problem ID: 1141
 * Link: https://cses.fi/problemset/task/1141/
 *
 * Topics:
 *   - Two Pointers
 *   - Sliding Window
 *   - Variable-size Sliding Window
 *   - Sorted Sets
 *   - Distinct Elements
 *   - Longest Valid Subarray
 *
 * Approach: Two Pointers + Sliding Window + Set
 *   - Maintain a sliding window [i, r) containing
 *     only distinct elements.
 *   - Use a set to track the elements currently
 *     present in the window.
 *   - For each left endpoint i, expand the right
 *     pointer r as far as possible while maintaining
 *     the uniqueness invariant.
 *   - Stop expanding when a duplicate is encountered
 *     or the right pointer reaches the end of the array.
 *   - Update the maximum valid window length:
 *
 *         ans = max(ans, r - i).
 *
 *   - Remove a[i] from the set before advancing
 *     the left pointer to the next position.
 *   - Continue expanding from the current right pointer
 *     instead of restarting the entire window.
 *
 * Key Observations:
 *   - The window uses a half-open interval [i, r),
 *     where r points to the next unprocessed element.
 *   - Therefore, the window length is r - i,
 *     not r - i + 1.
 *   - The right pointer never needs to move backward.
 *   - Each element is inserted and erased exactly once.
 *   - A set is sufficient because the window invariant
 *     guarantees that all elements are distinct.
 *   - Unlike fixed-size sliding windows, the window
 *     size changes according to the validity constraint.
 *
 * Time Complexity: O(N log N)
 *   - Both pointers move forward at most N times.
 *   - Set insertion, deletion, and lookup: O(log N).
 *   - Total number of set operations: O(N).
 *
 * Auxiliary Space Complexity: O(N)
 *   - The set may contain up to N distinct elements.
 *   - Excludes the input array.
 *
 * Alternative Approaches:
 *   - Sliding Window + Unordered Set:
 *       Expected O(N) time, O(N) space.
 *   - Two Pointers + Last Occurrence Map:
 *       O(N log N) time, O(N) space.
 *   - Two Pointers + Last Occurrence Unordered Map:
 *       Expected O(N) time, O(N) space.
 */



int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // Use a set to check whether an element has existed in the current window or not
    // If yes -> shrinking window by increase left pointer

    // Two Pointer + Sliding Window + Set
    ll ans = 1;
    set<ll> s;
    ll r = 0;
    for(ll i = 0; i < n; i++){
        while(r < n && !s.count(a[r])){
            s.insert(a[r]);
            r++;
        }
        ans = max(ans, r - i);
        s.erase(a[i]);
    }
    cout << ans;
}