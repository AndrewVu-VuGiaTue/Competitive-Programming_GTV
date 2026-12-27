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
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
const ll six = 1e6;
/*
 * Problem: Pyramid Array
 * Platform: CSES Problem Set
 * Problem ID: 1747
 * Category: Additional Problems I
 * Link: https://cses.fi/problemset/task/1747
 *
 * Topics:
 *   - Greedy
 *   - Fenwick Tree (Binary Indexed Tree - BIT)
 *   - Coordinate Compression
 *   - Frequency Counting
 *   - Inversion Counting
 *   - Bidirectional Traversal
 *   - Contribution Technique
 *
 * Key Observations:
 *   - A valid pyramid array consists of a strictly increasing
 *     part followed by a strictly decreasing part.
 *
 *   - The maximum element must be the peak of the pyramid.
 *
 *   - The smallest element must be placed at either the
 *     leftmost or rightmost position of the remaining array.
 *
 *   - After fixing the smallest element, the relative order
 *     of all remaining elements remains unchanged.
 *
 *   - Therefore, each greedy decision is independent of
 *     subsequent decisions.
 *
 *   - For each element a[i], define:
 *       L[i] = number of greater elements to its left.
 *       R[i] = number of greater elements to its right.
 *
 *   - Moving a[i] to the left costs L[i] adjacent swaps.
 *     Moving a[i] to the right costs R[i] adjacent swaps.
 *
 *   - The optimal contribution of each element is:
 *       cost[i] = min(L[i], R[i])
 *
 *   - Final Answer:
 *       ans = sum(min(L[i], R[i]))
 *
 * Approach 1: Two Frequency Fenwick Trees
 *   1. Compress all array values into 1-indexed ranks while
 *      preserving their relative ordering.
 *
 *   2. Traverse the array from left to right:
 *        - Query the number of previously processed elements
 *          with ranks greater than rank(a[i]).
 *        - Store the result in L[i].
 *        - Add the current element to the first Fenwick Tree.
 *
 *   3. Traverse the array from right to left:
 *        - Query the number of previously processed elements
 *          with ranks greater than rank(a[i]).
 *        - Store the result in R[i].
 *        - Add the current element to the second Fenwick Tree.
 *
 *   4. Apply the greedy contribution technique by summing
 *      min(L[i], R[i]) over all array positions.
 *
 * Implementation Notes:
 *   - Both Fenwick Trees operate on the compressed value domain.
 *   - Query before update ensures that only previously
 *     processed elements contribute to the current count.
 *   - Querying [rank + 1, N] counts strictly greater elements.
 *   - Removing duplicate coordinates is unnecessary because
 *     all input values are guaranteed to be distinct.
 *   - No actual adjacent swaps or array rearrangements are needed.
 *   - Use long long to prevent overflow in the final answer.
 *
 * Complexity:
 *   - Coordinate Compression: O(N log N)
 *   - Left-to-Right Traversal: O(N log N)
 *   - Right-to-Left Traversal: O(N log N)
 *   - Answer Aggregation: O(N)
 *   - Total Time: O(N log N)
 *   - Space: O(N)
 */



// Fenwick Tree
struct Fenwick{
    ll n; 
    vector<ll> tree;
    Fenwick(ll n) : n(n), tree(n + 1){};

    // Update: log N
    void update(ll i, ll val){
        for(; i <= n; i += i & -i) tree[i] += val;
    }

    // Prefix sum: log N
    ll prefix(ll i){
        ll res = 0;
        for(; i > 0; i -= i & -i) res += tree[i];
        return res;
    }

    // Query: log N
    ll query(ll l, ll r){
        return prefix(r) - prefix(l - 1);
    }
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // Observation: For the smallest element a[i], there are only 2 possible positions:
    // - Case 1: leftmost
    // - Case 2: rightmost
    // -> Count number of elements to left and to the right such that a[j] > a[i]
    // -> Inversion counting -> min(L[i], R[i]) -> apply the same rules for other elements after processing the smallest

    // Approach 1: 2 Fenwick Trees (based on value rank) + Coordinate Compression
    // Coordinate Compression
    vector<ll> coords = a;
    sort(coords.begin(), coords.end());
    // Mapping 
    for(ll i = 0; i < n; i++) a[i] = lower_bound(coords.begin(), coords.end(), a[i]) - coords.begin() + 1;

    // fw1 for left, fw2 for right
    Fenwick fw1(n), fw2(n);
    vector<ll> L(n + 1), R(n + 1);

    // Start with left
    for(ll i = 0; i < n; i++){
        // Find number of elements > a[i] to the left
        L[i] = fw1.query(a[i] + 1, n); // query
        fw1.update(a[i], 1); // update
    }

    // Right processing
    for(ll i = n - 1; i >= 0; i--){
        // Find number of elements > a[i] to the right
        R[i] = fw2.query(a[i] + 1, n); // query
        fw2.update(a[i], 1); // update current value
    }

    ll ans = 0;
    for(ll i = 0; i < n; i++) ans += min(L[i], R[i]);
    cout << ans;
}

