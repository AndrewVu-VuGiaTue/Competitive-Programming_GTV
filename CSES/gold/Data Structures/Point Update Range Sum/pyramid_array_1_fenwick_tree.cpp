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
 *   - Existence Counting
 *   - Dynamic Element Removal
 *   - Sorting
 *   - Inversion Counting
 *   - Contribution Technique
 *
 * Approach 2: Single Fenwick Tree over Original Indices
 *
 * Key Observations:
 *   - The smallest remaining element must be placed at either
 *     the leftmost or rightmost position of the remaining array.
 *
 *   - Moving this element to either endpoint does not change
 *     the relative ordering of the other remaining elements.
 *
 *   - Therefore, each greedy decision can be optimized independently.
 *
 *   - For the current smallest remaining element at position pos:
 *       L = number of active elements to its left.
 *       R = number of active elements to its right.
 *
 *   - The minimum number of adjacent swaps required is:
 *       cost = min(L, R)
 *
 *   - Processing elements in ascending order of their values
 *     guarantees that all other active elements are greater
 *     than the current element.
 *
 * Algorithm:
 *   1. Store each element as a pair {value, original_index}.
 *
 *   2. Sort all pairs in ascending order of their values.
 *
 *   3. Initialize a Fenwick Tree over the original index domain:
 *        active[i] = 1: element has not been processed.
 *        active[i] = 0: element has already been processed.
 *
 *   4. Process elements from smallest to largest:
 *        - Count active elements to the left:
 *            L = prefix(pos - 1)
 *        - Count active elements to the right:
 *            R = query(pos + 1, N)
 *        - Accumulate the minimum contribution:
 *            ans += min(L, R)
 *        - Deactivate the current element:
 *            update(pos, -1)
 *
 *   5. Output the accumulated minimum number of adjacent swaps.
 *
 * Implementation Notes:
 *   - The Fenwick Tree operates on original array indices,
 *     rather than compressed value ranks.
 *
 *   - Coordinate compression is unnecessary.
 *
 *   - No actual adjacent swaps or index shifting are required.
 *     Removing an element preserves the relative ordering
 *     of all other active elements.
 *
 *   - Both left and right queries must exclude the current element.
 *
 *   - Fenwick updates are additive, so deactivation requires
 *     adding -1 rather than assigning 0.
 *
 *   - Each element is activated initially and removed exactly once.
 *
 * Complexity:
 *   - Sorting: O(N log N)
 *   - Fenwick Tree Initialization: O(N log N)
 *   - Left/Right Counting: O(log N) per element
 *   - Element Removal: O(log N) per element
 *   - Total Time: O(N log N)
 *   - Space: O(N)
 *
 * Optional Optimization:
 *   - Since all elements are initially active, the Fenwick Tree
 *     can be constructed directly in O(N):
 *       tree[i] = i & -i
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

    // Approach 2: Single Fenwick Tree (based on original index) + Existence Counting
    vector<pll> v; // {value, index}
    for(ll i = 0; i < n; i++) v.push_back({a[i], i + 1});
    // Sort in ascending order to process smallest elements first
    sort(v.begin(), v.end());

    // Fenwick to manage the existence of an element
    // active[i] = 1: has not been processed yet
    // active[i] = 0: has been processed
    Fenwick fw(n);
    // Initially, all elements have not been processed yet
    for(ll i = 1; i <= n; i++) fw.update(i, 1);

    ll ans = 0;
    for(auto [val, pos] : v){
        ll left = fw.prefix(pos - 1); // number of elements the smallest needing switching to the left
        ll right = fw.query(pos + 1, n); // number to the right
        ans += min(left, right);

        fw.update(pos, -1); // update Fenwick Tree after processing the current value
    }   
    cout << ans;
}

