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
 * Problem: List Removals
 * Platform: CSES Problem Set
 * Problem ID: 1749
 * Category: Range Queries
 * Link: https://cses.fi/problemset/task/1749
 *
 * Topics:
 *   - Fenwick Tree (Binary Indexed Tree - BIT)
 *   - Binary Search
 *   - First True Binary Search
 *   - Order Statistics
 *   - Finding the K-th Element
 *   - Dynamic Prefix Sum
 *   - Alive Indicator Array
 *   - Logical Deletion
 *   - Generic Lambda
 *
 * Approach:
 *   - Maintain the original array without physically
 *     removing or shifting its elements.
 *   - Represent the existence of each element using:
 *         alive[i] = 1 if the element still exists.
 *         alive[i] = 0 if the element has been removed.
 *   - Build a Fenwick Tree over the alive indicator array.
 *   - The prefix sum represents the number of remaining
 *     elements within the original index range [1, i].
 *   - For each removal position k, use first_true binary
 *     search to find the smallest original index idx
 *     satisfying:
 *         prefix(idx) >= k.
 *   - Output the corresponding original value a[idx].
 *   - Logically remove the element by performing:
 *         fw.update(idx, -1).
 *
 * Key Observations:
 *   - Physically removing elements from a vector requires
 *     O(N) shifting operations in the worst case.
 *   - Logical deletion preserves original array indices.
 *   - BIT indices represent original positions rather
 *     than element values or compressed ranks.
 *   - Since alive indicators are non-negative, their
 *     prefix sums form a monotonically non-decreasing
 *     sequence.
 *   - The predicate prefix(mid) >= k is monotonic,
 *     allowing the use of first_true binary search.
 *   - Finding the first valid index is necessary because
 *     removed elements may create equal consecutive
 *     prefix sums.
 *   - The binary search space remains [1, N] regardless
 *     of the number of remaining elements.
 *   - Coordinate compression is unnecessary since the
 *     Fenwick Tree operates on original indices.
 *   - Duplicate element values do not affect correctness.
 *   - Binary search performs O(log N) iterations,
 *     each requiring an O(log N) prefix query.
 *   - The k-th element search can be further optimized
 *     to O(log N) using Fenwick Tree binary lifting.
 *
 * Complexity:
 *   - Build Fenwick Tree: O(N log N)
 *   - Prefix Sum Query: O(log N)
 *   - Find K-th Element: O(log^2 N)
 *   - Logical Deletion: O(log N)
 *   - Total Time: O(N log^2 N)
 *   - Space: O(N)
 *   - Auxiliary Space per Operation: O(1)
 *
 * Implementation:
 *   - 1-indexed original array and Fenwick Tree.
 *   - Fenwick Tree storage of size N + 1.
 *   - Alive indicators initialized to one.
 *   - Lowbit extraction using i & (-i).
 *   - Generic lambda for first_true binary search.
 *   - Point addition of -1 for logical deletion.
 *   - Static original indices with dynamic element ranks.
 *   - 64-bit integer representation.
 */



// Fenwick Tree
struct Fenwick{
    ll n; 
    vector<ll> tree;
    Fenwick(ll n) : n(n), tree(n + 1){};

    // Update: log(N)
    void update(ll i, ll val){
        for(; i <= n; i += i & -i) tree[i] += val;
    }

    // Prefix sum: number of elements alive in the range [1, i] ~ log(N)
    ll prefix(ll i){
        ll res = 0;
        for(; i > 0; i -= i & -i) res += tree[i];
        return res;
    }

    // Query: log(N)
    ll query(ll l, ll r){
        return prefix(r) - prefix(l - 1);
    }
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<ll> a(n + 1, 0), p(n + 1, 0);
    for(ll i = 1; i <= n; i++) cin >> a[i];
    for(ll i = 1; i <= n; i++) cin >> p[i];

    // Fenwick Tree + Binary Search to find k-th element 
    // Fenwick tree maintain the number of elements existing in range [1, i]
    // Binary search: first_true to find prefix(mid) >= k
    
    // first_true function
    auto first_true = [&](ll lo, ll hi, auto f){
        while(lo < hi){
            ll mid = lo + (hi - lo) / 2;
            if(f(mid)) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    };

    // Build Fenwick Tree
    Fenwick fw(n);
    for(ll i = 1; i <= n; i++){
        fw.update(i, 1);
    }
    
    // Start removing
    for(ll i = 1; i <= n; i++){
        // finding the k-th element: log^2(N)
        ll idx = first_true(1, n, [&](ll x){
            return fw.prefix(x) >= p[i];
        });

        cout << a[idx] << " ";
        fw.update(idx, -1); // use idx as the BIT operates on the index [1, n] from the original array
    }
    
}

