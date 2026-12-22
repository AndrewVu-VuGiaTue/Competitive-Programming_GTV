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
 * Problem: Inversion Count
 * Platform: SPOJ
 * Problem ID: INVCNT
 * Link: https://www.spoj.com/problems/INVCNT/
 *
 * Topics:
 *   - Fenwick Tree (Binary Indexed Tree - BIT)
 *   - Frequency Counting
 *   - Coordinate Compression
 *   - Inversion Counting
 *   - Contribution Counting
 *   - Right-to-Left Traversal
 *   - Order Statistics
 *   - Binary Search
 *   - Bit Manipulation
 *
 * Approach:
 *   - An inversion is a pair (i, j) satisfying:
 *         i < j and a[i] > a[j].
 *   - Compress the original values into 1-indexed ranks
 *     using sorting, unique(), and lower_bound().
 *   - Construct a Fenwick Tree over the frequency array
 *     of compressed values rather than original positions.
 *   - Traverse the array from right to left, fixing i
 *     and counting valid indices j on its right.
 *   - For each element a[i]:
 *       1. Count previously processed elements strictly
 *          smaller than a[i] using prefix(a[i] - 1).
 *       2. Add this contribution to the total inversions.
 *       3. Insert a[i] into the frequency BIT by adding 1
 *          at its compressed rank.
 *
 * Key Observations:
 *   - Coordinate compression preserves relative ordering:
 *         a[i] > a[j] <=> rank(a[i]) > rank(a[j]).
 *   - BIT indices represent value ranks, not original
 *     array positions.
 *   - prefix(x) returns the number of inserted elements
 *     whose compressed ranks are less than or equal to x.
 *   - Right-to-left traversal guarantees j > i.
 *   - prefix(a[i] - 1) guarantees a[j] < a[i].
 *   - Query before update maintains the invariant that
 *     the BIT contains only previously processed elements.
 *   - Every inversion is counted exactly once through
 *     the contribution of its left endpoint.
 *   - Traversal handles the index constraint, while
 *     frequency queries handle the value constraint.
 *   - The maximum possible number of inversions is
 *     N * (N - 1) / 2, requiring 64-bit integers.
 *
 * Complexity (per test case):
 *   - Coordinate Compression: O(N log N)
 *   - Point Update: O(log N)
 *   - Prefix Frequency Query: O(log N)
 *   - Inversion Counting: O(N log N)
 *   - Total Time: O(N log N)
 *   - Space: O(N)
 *
 * Implementation:
 *   - 0-indexed original array.
 *   - 1-indexed compressed ranks and Fenwick Tree.
 *   - BIT storage of size M + 1, where M is the number
 *     of distinct values.
 *   - Lowbit extraction using i & (-i).
 *   - Right-to-left contribution counting.
 *   - Query-before-update pattern.
 *   - 64-bit integers for the inversion count.
 */



// Fenwick Tree + Frequency Array for counting
struct Fenwick{
    ll n; 
    vector<ll> tree;

    // Constructor, Fenwick Tree (BIT) for 1-indexed array
    // Use Coordinate Compression based on rank for Fenwick
    Fenwick(ll n) : n(n), tree(n + 1, 0){};

    //  Update function - Point Addition (log N)
    void update(ll i, ll val){
        for(; i <= n; i += i & -i) tree[i] += val;
    }

    // Prefix function - number of elements <= a[i]
    ll prefix(ll i){ // Use with Coordinate Compression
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
    ll t; cin >> t;

    while(t--){
        ll n; cin >> n;
        vector<ll> a(n);
        for(auto &x : a) cin >> x;

        // Coordinate Compression
        vector<ll> b = a;
        sort(b.begin(), b.end());
        b.erase(unique(b.begin(), b.end()), b.end());

        // if a[i] > a[j] -> rank(a[i]) > rank(a[j]) (rank ~ frequency array index)
        for(ll i = 0; i < n; i++){ // 1-index conversion for Fenwick Tree
            a[i] = lower_bound(b.begin(), b.end(), a[i]) - b.begin() + 1;
        } 

        // BIT stores frequencies of compressed values
        Fenwick fw(b.size());
        ll ans = 0;
        
        // i < j, a[i] > a[j] -> fixed i, find j > i, a[j] < a[i]
        // -> traverse from right to left (approach 1)
        for(ll i = n - 1; i >= 0; i--){
            // query before updating ~ only considering already processed elements, not the current
            ans += fw.prefix(a[i] - 1); // prefix(a[i]) stores the number of elements <= a[i]
            fw.update(a[i], 1); // add 1 to frequency
        }
        cout << ans << "\n";
    }
}

