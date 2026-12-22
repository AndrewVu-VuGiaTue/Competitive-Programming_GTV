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
 * Problem: Dynamic Range Sum Queries
 * Platform: CSES Problem Set
 * Problem ID: 1648
 * Category: Range Queries
 * Link: https://cses.fi/problemset/task/1648
 *
 * Topics:
 *   - Fenwick Tree (Binary Indexed Tree - BIT)
 *   - Dynamic Prefix Sum
 *   - Bit Manipulation
 *   - Least Significant Set Bit (Lowbit)
 *   - Point Addition Update
 *   - Point Assignment Update
 *   - Range Sum Query
 *
 * Approach:
 *   - Construct a 1-indexed Fenwick Tree of size N + 1.
 *   - Each tree[i] stores the sum of the segment
 *     [i - lowbit(i) + 1, i].
 *   - Initialize the Fenwick Tree by performing N point
 *     addition updates on an initially empty tree.
 *   - Convert point assignment into point addition:
 *         delta = new_value - old_value.
 *   - Maintain the original array to calculate delta
 *     efficiently and synchronize it after each update.
 *   - Perform point updates by traversing all affected
 *     nodes using i += lowbit(i).
 *   - Calculate prefix sums by collecting disjoint segments
 *     using i -= lowbit(i).
 *   - Answer inclusive range sum queries using:
 *         query(l, r) = prefix(r) - prefix(l - 1).
 *
 * Key Observations:
 *   - lowbit(i) = i & (-i) extracts the least significant
 *     set bit of i.
 *   - lowbit(i) is the largest power of two dividing i.
 *   - Every positive integer i can be represented as:
 *         i = (2*m + 1) * lowbit(i).
 *   - Adding lowbit(i) moves to the next affected node
 *     whose segment contains the current segment.
 *   - The segment length at least doubles after each
 *     update traversal step.
 *   - No affected nodes are skipped during update traversal.
 *   - Subtracting lowbit(i) removes the least significant
 *     set bit and moves to the remaining unprocessed prefix.
 *   - Prefix query traversal partitions the prefix into
 *     disjoint segments without gaps or double counting.
 *   - Point assignment requires converting the new value
 *     into a delta rather than directly updating with it.
 *   - Fenwick Tree efficiently maintains dynamic prefix sums
 *     with lower memory usage than standard segment trees.
 *
 * Complexity:
 *   - Build: O(N log N)
 *   - Point Update: O(log N)
 *   - Prefix Sum: O(log N)
 *   - Range Sum Query: O(log N)
 *   - Total Time: O((N + Q) log N)
 *   - Space: O(N)
 *   - Auxiliary Space per Operation: O(1)
 *c
 * Implementation:
 *   - 1-indexed original array and Fenwick Tree.
 *   - Fenwick Tree storage of size N + 1.
 *   - Iterative update and query traversal.
 *   - Lowbit extraction using bitwise AND.
 *   - Delta-based point assignment.
 *   - Inclusive range queries [l, r].
 *   - 64-bit integers to prevent integer overflow.
 */



// Fenwick Tree
struct Fenwick{
    ll n; 
    vector<ll> tree;

    // Constructor, Fenwick Tree (BIT) for 1-indexed array
    Fenwick(ll n) : n(n), tree(n + 1, 0){};

    // Update
    void update(ll i, ll val){
        for(; i <= n; i += i & -i) tree[i] += val;
    }

    // Prefix sum for range [1, i]
    ll prefix(ll i){
        ll res = 0;
        for(; i > 0; i -= i & -i) res += tree[i];
        return res;
    }

    // Range query [l, r]
    ll query(ll l, ll r){
        return prefix(r) - prefix(l - 1);
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    Fenwick fw(n); // Fenwick Tree for 1 indexed array

    // 1 indexed array
    vector<ll>a(n + 1, 0);
    for(ll i = 1; i <= n; i++){
        ll x; cin >> x;
        a[i] = x;
        // Initially, all the node (sum from i - lowbit(i) + 1, i) starts with 0
        fw.update(i, x); 
    }

    while(q--){
        ll type; cin >> type;
        if(type == 1){
            ll k, u; cin >> k >> u;
            ll delta = u - a[k];
            fw.update(k, delta); 
            a[k] = u;
        }
        else{
            ll l, r; cin >> l >> r;
            cout << fw.query(l, r) << "\n";
        }
    }
}

