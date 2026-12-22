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
 *   - Direct Iterative Segment Tree
 *   - Dual Segment Tree
 *   - Range Addition Update
 *   - Point Query
 *   - Range Update Point Query (RUPQ)
 *   - Segment Decomposition
 *   - Parity-based Traversal
 *   - Lazy Update
 *   - Ancestor Contribution Accumulation
 *
 * Approach:
 *   - Construct a compact iterative segment tree with
 *     an array of size 2 * N.
 *   - Each node stores the accumulated additive updates
 *     applied directly to its covered segment, rather
 *     than the sum of elements within that segment.
 *   - Initialize each original array element through
 *     a single-element range update:
 *         sg.update(i, i, a[i]).
 *   - Decompose each range update [l, r] into disjoint
 *     segments using parity-based boundary traversal:
 *       1. If l is odd, add val to tree[l] and increment l.
 *       2. If r is even, add val to tree[r] and decrement r.
 *       3. Move both boundaries to their parents.
 *   - Answer a point query by traversing from the
 *     corresponding leaf to the root and accumulating
 *     all additive contributions along the path.
 *
 * Key Observations:
 *   - Unlike a standard range sum segment tree, each
 *     node stores additive tags instead of aggregated sums.
 *   - Range decomposition produces disjoint segments
 *     that collectively cover the entire update range.
 *   - Incrementing l and decrementing r remove already
 *     processed boundary nodes before moving to parents.
 *   - Only unprocessed segments are carried to the
 *     next iteration, preventing double counting.
 *   - Every range update affecting a queried position
 *     contributes exactly once along its ancestor path.
 *   - Overlapping range updates accumulate independently.
 *   - No parent recomputation or merge function is needed.
 *   - No explicit propagation to children is required.
 *   - Initial array values are stored at leaf nodes,
 *     so point queries directly return current values.
 *   - A single-element range update takes one iteration,
 *     allowing initialization in O(N).
 *   - This structure is the dual of a standard segment
 *     tree supporting point updates and range queries.
 *   - Neither a difference array nor full lazy propagation
 *     is required for range addition and point queries.
 *
 * Complexity:
 *   - Initialization: O(N)
 *   - Range Addition Update: O(log N)
 *   - Point Query: O(log N)
 *   - Total Time: O(N + Q log N)
 *   - Space: O(N)
 *   - Auxiliary Space per Operation: O(1)
 *
 * Implementation:
 *   - 1-indexed original array.
 *   - Compact iterative segment tree of size 2 * N.
 *   - Leaf mapping: tree[N + i - 1].
 *   - Inclusive range updates [l, r].
 *   - Parity-based segment decomposition.
 *   - Additive tags stored at selected nodes.
 *   - Leaf-to-root accumulation for point queries.
 *   - No power-of-two padding.
 *   - No recursion or difference array.
 *   - 64-bit integers to prevent integer overflow.
 */

 

// Direct Iterative Segment Tree
// tree[node] now carries the additive value for the range [l, r]
struct Segtree{
    ll n;
    vector<ll> tree;
    Segtree(ll n) : n(n), tree(2 * n, 0){};


    // Update: log(N)
    void update(ll l, ll r,ll val){
        // convert into the segment tree index
        l += n - 1;
        r += n - 1;

        while(l <= r){
            // case 1: left boundary belongs to the right subtree
            if(l % 2 == 1){
                tree[l] += val;
                l++;
            }
            // case 2: right boundary belongs to the left subtree
            if(r % 2 == 0){
                tree[r] += val;
                r--;
            }
            // move to parents
            l /= 2; r /= 2;
        }
    }

    // Query: log(N)
    ll query(ll pos){
        // convert to the segment tree index
        pos += n - 1;
        ll res = 0;
        while(pos > 0){
            res += tree[pos];
            pos /= 2;
        }
        return res;
    }

};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    vector<ll> a(n + 1);
    a[0] = 0;
    for(ll i = 1; i <= n; i++) cin >> a[i]; // 1 index

    
    // Build Direct Iterative Segment Tree
    Segtree sg(n);
    for(ll i = 1; i <= n; i++)sg.update(i, i, a[i]);

    while(q--){
        ll type; cin >> type;
        if(type == 1){
            ll a, b, u; cin >> a >> b >> u;
            sg.update(a, b, u);
        }
        else{
            ll k; cin >> k;
            cout << sg.query(k) << "\n"; // Accumulate all additions along the leaf-to-root path
        }
    }
    
}

