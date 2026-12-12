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
 * Problem: Haybale Feast
 * Contest: USACO 2017 December - Gold
 * Problem 3
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=767
 *
 * Topics:
 *   - Two Pointers
 *   - Sliding Window
 *   - Variable-size Sliding Window
 *   - Sorted Sets
 *   - Multiset
 *   - Running Sum
 *   - Dynamic Maximum Query
 *   - Minimax Optimization
 *   - Monotonicity
 *
 * Approach: Sliding Window + Running Sum + Multiset
 *   - Maintain a half-open sliding window [l, r).
 *   - Maintain the total flavor of the current window
 *     using a running sum.
 *   - Maintain all spiciness values in a multiset
 *     to support dynamic maximum queries.
 *
 *   - For each left endpoint l, expand the right pointer
 *     until the total flavor reaches at least M
 *     or the right pointer reaches the end of the array.
 *
 *   - Expansion:
 *
 *         flavor += a[r].first;
 *         s.insert(a[r].second);
 *         r++;
 *
 *   - Once the flavor requirement is satisfied,
 *     retrieve the maximum spiciness in O(1):
 *
 *         ans = min(ans, *s.rbegin());
 *
 *   - Shrink the window from the left:
 *
 *         flavor -= a[l].first;
 *         s.erase(s.find(a[l].second));
 *
 *   - Continue expanding from the current right pointer
 *     without restarting the window.
 *
 * Key Observations:
 *   - All flavor values are positive, so expanding
 *     the window increases its total flavor.
 *   - Expanding a window cannot decrease its maximum
 *     spiciness.
 *   - Therefore, once the flavor requirement is satisfied,
 *     further expansion cannot improve the answer
 *     for the current left endpoint.
 *   - For each left endpoint, it is sufficient to find
 *     the smallest right endpoint satisfying flavor >= M.
 *   - Removing an element cannot increase total flavor,
 *     so the required right endpoint never moves backward.
 *   - Both pointers move only forward, eliminating
 *     the need for binary search or repeated range queries.
 *   - Multiset handles duplicate spiciness values correctly.
 *   - Use erase(find(x)) to remove exactly one occurrence.
 *   - Use long long to prevent overflow in total flavor.
 *
 * Invariants:
 *   - flavor equals the sum of all flavor values in [l, r).
 *   - The multiset contains exactly the spiciness values
 *     of all haybales in [l, r).
 *   - *s.rbegin() equals the maximum spiciness
 *     whenever the current window is non-empty.
 *
 * Time Complexity: O(N log N)
 *   - Both pointers advance at most N times.
 *   - Each haybale is inserted and removed exactly once.
 *   - Multiset insertion and deletion: O(log N).
 *   - Running sum update: O(1).
 *   - Maximum spiciness query: O(1).
 *
 * Auxiliary Space Complexity: O(N)
 *   - The multiset may contain up to N spiciness values.
 *   - Running sum and pointers require O(1) extra space.
 *   - Excludes the input array.
 *
 * Alternative Approaches:
 *   - Sliding Window + Running Sum + Monotonic Deque:
 *       O(N) time, O(N) auxiliary space.
 *   - Binary Search on Maximum Spiciness + Linear Scan:
 *       O(N log S) time, O(1) auxiliary space,
 *       where S is the maximum spiciness value.
 *
 * Related Problems:
 *   - LeetCode 239 - Sliding Window Maximum.
 *   - CSES 1644 - Maximum Subarray Sum II.
 *   - Codeforces 616D - Longest k-Good Segment.
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("hayfeast.in", "r", stdin); freopen("hayfeast.out", "w", stdout);
    ll n, m; cin >> n >> m;
    vector<pll> a(n);
    for(ll i = 0; i < n; i++) cin >> a[i].first >> a[i].second;


    // Sliding Window + 2 Pointers
    ll ans = INF; // always guarantee to have at least 1 answer -> no need to worry about initialization
    ll r = 0;
    ll flavor = 0;
    multiset<ll> s; // for querying max spiciness in the interval and deleting element when shrinking window
    for(ll l = 0; l < n; l++){
        while(r < n && flavor < m){ // Once reaching the requirement, no need to expand the window as spiciness >= 1
            flavor += a[r].first;
            s.insert(a[r].second);
            r++;
        }
        // Update current window
        if(flavor >= m) ans = min(ans, *s.rbegin());

        // Shrinking window from left end point
        flavor -= a[l].first;
        s.erase(s.find(a[l].second));
    }
    cout << ans;
}