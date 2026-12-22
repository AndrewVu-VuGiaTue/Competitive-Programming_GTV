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
 * Problem: Range Update Queries
 * Platform: CSES Problem Set
 * Problem ID: 1651
 * Category: Range Queries
 * Link: https://cses.fi/problemset/task/1651
 *
 * Topics:
 *   - Segment Tree
 *   - Iterative Segment Tree
 *   - Difference Array
 *   - Range Addition Update
 *   - Point Query
 *   - Range Update Point Query (RUPQ)
 *   - Dynamic Prefix Sum
 *   - Bottom-up Construction
 *   - Index Manipulation
 *   - Problem Transformation
 *
 * Approach:
 *   - Construct the difference array of the original array:
 *         diff[i] = a[i] - a[i - 1].
 *   - Build a compact iterative segment tree over the
 *     difference array using bottom-up construction.
 *   - Transform each range addition on [l, r] into two
 *     point addition updates:
 *         diff[l] += u;
 *         diff[r + 1] -= u;
 *   - Apply both updates directly to the segment tree.
 *   - Perform point additions at the corresponding leaf
 *     nodes and recompute their ancestors.
 *   - Recover the current value at position k through
 *     a prefix sum query on the difference array:
 *         a[k] = sg.query(1, k).
 *   - Process inclusive range queries using index parity:
 *       1. If l is odd, collect tree[l] and increment l.
 *       2. If r is even, collect tree[r] and decrement r.
 *       3. Move both boundaries to their parents.
 *
 * Key Observations:
 *   - The prefix sum of a difference array reconstructs
 *     the corresponding original array value.
 *   - Range Addition Update is transformed into two
 *     Point Addition Updates.
 *   - Point Query is transformed into a Prefix Sum Query.
 *   - Point addition must be used instead of assignment:
 *         tree[pos] += val.
 *   - For a segment tree with logical size M:
 *         Leaf nodes:     [M, 2*M - 1].
 *         Internal nodes: [1, M - 1].
 *   - For non-root nodes:
 *         Even index -> Left child.
 *         Odd index  -> Right child.
 *   - Boundary nodes are collected separately whenever
 *     moving to their parents would include elements
 *     outside the query range.
 *   - Two accumulators can preserve the original order
 *     of collected segments when merged correctly.
 *   - An additional sentinel position at N + 1 eliminates
 *     boundary checks for range updates ending at N.
 *   - No power-of-two padding is required.
 *   - Lazy propagation is not required because range
 *     updates are transformed into point additions.
 *   - Iterative implementation avoids recursion overhead
 *     and reduces allocated segment tree storage.
 *
 * Complexity:
 *   - Build Difference Array: O(N)
 *   - Build Segment Tree: O(N)
 *   - Range Addition Update: O(log N)
 *   - Point Query: O(log N)
 *   - Total Time: O(N + Q log N)
 *   - Space: O(N)
 *   - Auxiliary Space per Operation: O(1)
 *
 * Implementation:
 *   - 1-indexed original array and difference array.
 *   - Compact iterative segment tree (bottom-up).
 *   - Logical tree size M = N + 1, including sentinel.
 *   - Segment tree storage of size 2 * (N + 1).
 *   - Addition as the merge function.
 *   - Zero as the identity element.
 *   - Two boundary updates per range addition.
 *   - Parity-based range query traversal.
 *   - Inclusive prefix sum queries [1, k].
 *   - Dual accumulators for range queries.
 *   - 64-bit integers to prevent integer overflow.
 */



// Iterative Segment Tree
struct Segtree{
    ll n;
    vector<ll> tree;
    Segtree(ll n) : n(n), tree(2 * n, 0){};

    // Merge function for sum segment tree (prefix sum), identity element = 0
    ll merge(ll a, ll b){
        return a + b;
    }

    // Build: O(N)
    void build(const vector<ll> &a){
        // index from n to 2 * n - 1 is for the leaf nodes
        for(ll i = 1; i <= n; i++) tree[i + n - 1] = a[i];

        // index from 1 to n - 1 is for the internal nodes of the segment tree
        for(ll i = n - 1; i >= 1; i--) tree[i] = merge(tree[2 * i], tree[2 * i + 1]);
    }

    // Update: log(N)
    void update(ll pos, ll val){
        pos += n - 1; // convert to the index of the leaf node of the segment tree
        tree[pos] += val;

        while(pos > 1){
            pos /= 2;
            tree[pos] = merge(tree[2 * pos], tree[2 * pos + 1]);
        }
    }

    // Query: log(N)
    ll query(ll l, ll r){
        // convert into the index of the segment tree
        l += n - 1;
        r += n - 1;
        ll left = 0; 
        ll right = 0;

        while(l <= r){
            // case 1: left boundary belongs to the right subtree
            if(l % 2 == 1){
                left = merge(left, tree[l]);
                l++;
            }

            // case 2: right boundary belongs to the left subtree
            if(r % 2 == 0){
                right = merge(tree[r], right);
                r--;
            }

            // move to parents
            l /= 2; r /= 2;
        }
        return merge(left, right);
    }

};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    vector<ll> a(n + 1);
    a[0] = 0;
    for(ll i = 1; i <= n; i++) cin >> a[i]; // 1 index

    // Approach: Segment Tree + Difference Array
    
    // Build difference array
    vector<ll> diff(n + 2, 0);
    for(ll i = 1; i <= n; i++) diff[i] = a[i] - a[i - 1];

    // Build Segment Tree based on difference array
    Segtree sg(n + 1);
    sg.build(diff);

    while(q--){
        ll type; cin >> type;
        if(type == 1){
            ll a, b, u; cin >> a >> b >> u;
            diff[a] += u; diff[b + 1] -= u;
            sg.update(a, u); sg.update(b + 1, -u);
        }
        else{
            ll k; cin >> k;
            cout << sg.query(1, k) << "\n"; // prefix sum of difference array from 1 to k
        }
    }
    
}

