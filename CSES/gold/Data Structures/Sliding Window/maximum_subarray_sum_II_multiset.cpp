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
 * Problem: Maximum Subarray Sum II
 * Platform: CSES Problem Set
 * Category: Sorting and Searching
 * Problem ID: 1644
 * Link: https://cses.fi/problemset/task/1644
 *
 * Topics:
 *   - Prefix Sum
 *   - Sliding Window
 *   - Two Pointers
 *   - Sorted Sets
 *   - Multiset
 *   - Dynamic Minimum Query
 *   - Maximum Subarray Sum
 *
 * Approach: Prefix Sum + Sliding Window + Multiset
 *   - Compute a 1-indexed prefix sum array with prefix[0] = 0.
 *   - Express the sum of a subarray [j + 1, i] as:
 *         sum(j + 1, i) = prefix[i] - prefix[j].
 *   - Since the subarray length must satisfy:
 *         a <= i - j <= b,
 *     the valid range of prefix indices is:
 *         i - b <= j <= i - a.
 *   - For each right endpoint i, maximize the subarray sum
 *     by minimizing prefix[j] over all valid indices j.
 *   - Maintain the valid prefix sums using a multiset.
 *   - Remove the expired prefix sum prefix[i - b - 1]
 *     whenever i > b.
 *   - Insert the newly eligible prefix sum prefix[i - a].
 *   - Query the minimum prefix sum using *s.begin().
 *   - Update the global answer:
 *         ans = max(ans, prefix[i] - *s.begin()).
 *
 * Key Observations:
 *   - Transform a constrained maximum subarray sum problem
 *     into a sliding window minimum query on prefix sums.
 *   - The sliding window operates on prefix indices,
 *     not directly on the original array.
 *   - Multiset handles duplicate prefix sums correctly.
 *   - Initialize ans with -INF to handle all-negative arrays.
 *
 * Time Complexity: O(N log(B - A + 2))
 *   - Prefix sum preprocessing: O(N).
 *   - Each insertion and deletion: O(log(B - A + 2)).
 *   - Minimum query: O(1).
 *
 * Auxiliary Space Complexity: O(N)
 *   - Prefix sum array: O(N).
 *   - Multiset: O(B - A + 1).
 *
 * Alternative Approach:
 *   - Prefix Sum + Monotonic Increasing Deque.
 *   - Time Complexity: O(N).
 *   - Auxiliary Space Complexity: O(N).
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, a, b; cin >> n >> a >> b;
    vector<ll> v(n);
    for(auto &x : v) cin >> x;

    // Since we are interested in getting the sum of value in array having length between [a, b]
    // -> prefix sum
    // we want to maximize the prefix[i] - prefix[j] and j is guaranteed to be in [i - b, i - a]

    // Compute prefix sum - 1 index
    vector<ll> prefix(n + 1, 0);
    for(ll i = 1; i <= n; i++) prefix[i] = prefix[i - 1] + v[i - 1];

    // Get the max 
    ll ans = -INF;
    multiset<ll> s; // use a multiset to get min and max of the prefix sum in the window length b - a + 1 (sliding window on prefix sum)
    for(ll i = a; i <= n; i++){ // use 1-index now
        if(i > b) s.erase(s.find(prefix[i - b - 1]));
        s.insert(prefix[i - a]);
        ans = max(ans, prefix[i] - *s.begin()); // the loop order ensured the validity of prefix sum
    }
    cout << ans;
}