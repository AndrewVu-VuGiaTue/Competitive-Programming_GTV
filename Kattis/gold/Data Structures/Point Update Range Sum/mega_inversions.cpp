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
 * Problem: Mega Inversions
 * Platform: Kattis
 * Problem ID: megainversions
 * Link: https://open.kattis.com/problems/megainversions
 *
 * Topics:
 *   - Fenwick Tree (Binary Indexed Tree - BIT)
 *   - Frequency Counting
 *   - Inversion Counting
 *   - Triple Inversion Counting
 *   - Contribution Counting
 *   - Bidirectional Traversal
 *   - Combinatorics
 *   - Multiplication Principle
 *   - Problem Decomposition
 *
 * Approach:
 *   - Count triples (i, j, k) satisfying:
 *         i < j < k and a[i] > a[j] > a[k].
 *   - Fix the middle element a[j] instead of either
 *     endpoint to decompose the problem into two
 *     independent subproblems.
 *   - Define:
 *         L[j] = number of i < j with a[i] > a[j].
 *         R[j] = number of k > j with a[k] < a[j].
 *   - Traverse from left to right using the first
 *     frequency BIT to calculate:
 *         L[j] = fw1.query(a[j] + 1, N).
 *   - Traverse from right to left using the second
 *     frequency BIT to calculate:
 *         R[j] = fw2.prefix(a[j] - 1).
 *   - Query before updating to maintain the invariant
 *     that each BIT contains only processed elements.
 *   - Apply the multiplication principle to calculate
 *     the contribution of each middle element:
 *         contribution(j) = L[j] * R[j].
 *   - Sum all contributions to obtain the answer:
 *         ans = sum(L[j] * R[j]).
 *
 * Key Observations:
 *   - Fixing the middle element makes the left and
 *     right selection conditions independent.
 *   - Every valid triple has exactly one middle index,
 *     ensuring that each triple is counted exactly once.
 *   - Selecting any valid left element and any valid
 *     right element guarantees a[i] > a[j] > a[k].
 *   - Choosing C(num, 2) smaller elements on one side
 *     is insufficient because their relative ordering
 *     may violate the decreasing condition.
 *   - BIT indices represent values rather than original
 *     array positions.
 *   - Left-to-right traversal guarantees i < j.
 *   - Right-to-left traversal guarantees j < k.
 *   - Strict frequency queries automatically exclude
 *     equal values and correctly handle duplicates.
 *   - Coordinate compression is unnecessary because
 *     every array value belongs to [1, N].
 *   - The maximum possible answer is C(N, 3), requiring
 *     64-bit integers.
 *
 * Complexity:
 *   - Left-to-Right Traversal: O(N log N)
 *   - Right-to-Left Traversal: O(N log N)
 *   - Contribution Counting: O(N)
 *   - Point Update: O(log N)
 *   - Frequency Query: O(log N)
 *   - Total Time: O(N log N)
 *   - Space: O(N)
 *
 * Implementation:
 *   - 1-indexed original array and Fenwick Trees.
 *   - Two independent frequency BITs of size N + 1.
 *   - Two contribution arrays L and R.
 *   - Lowbit extraction using i & (-i).
 *   - Query-before-update pattern.
 *   - Strict inequality frequency queries.
 *   - Middle-element contribution counting.
 *   - 64-bit integers to prevent integer overflow.
 */


// Fenwick Tree for inversion counting
// i < j < k such that a[i] > a[j] > a[k]
// -> shift the perspective to the middle element
// 2 sub-problems: i < j such that a[i] > a[j] and j < k such that a[j] > a[k]
struct Fenwick{
    ll n;
    vector<ll> tree;
    Fenwick(ll n) : n(n), tree(n + 1, 0){};

    // Update: log(N)
    void update(ll i, ll val){
        for(; i <= n; i += i & -i) tree[i] += val;
    }

    // Prefix sum on frequency array
    ll prefix(ll i){
        ll res = 0;
        for(; i > 0; i -= i & -i) res += tree[i];
        return res;
    }

    // Query function
    ll query(ll l, ll r){
        return prefix(r) - prefix(l - 1);
    }
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<ll> a(n + 1);
    for(ll i = 1; i <= n; i++) cin >> a[i]; // 1 index
    // a[i] from [1, n] -> no need for Coordinate Compression

    // sub-problem 1: i < j such that a[i] > a[j]
    vector<ll> L(n + 1, 0); // number of elements before a[j] satisfying the sub-problem 1
    Fenwick fw1(n);
    for(ll i = 1; i <= n; i++){
        // query first, update later
        L[i] = fw1.query(a[i] + 1, n);
        fw1.update(a[i], 1);
    }

    // sub-problem 2: j < k such that a[j] > a[k]
    vector<ll> R(n + 1, 0); // number of elements after a[j] satisfying the sub-problem 2
    Fenwick fw2(n);
    for(ll i = n; i >= 1; i--){
        // query first, update later
        R[i] = fw2.prefix(a[i] - 1);
        fw2.update(a[i], 1);
    }

    // Use multiplication rules L[i] * R[i] for each element a[i]
    ll ans = 0;
    for(ll i = 1; i <= n; i++) ans += L[i] * R[i];
    cout << ans;
    
}

