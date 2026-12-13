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
 *   - Segment Tree
 *   - Iterative Segment Tree
 *   - Point Assignment Update
 *   - Range Sum Query
 *   - Bottom-up Construction
 *   - Index Manipulation
 *   - Merge Function
 *   - Identity Element
 *   - Associativity / Monoid
 *
 * Approach:
 *   - Construct a compact iterative segment tree with
 *     an array of size 2 * N.
 *   - Map each original element a[i] to tree[N + i - 1].
 *   - Build internal nodes from bottom to top using addition
 *     as the merge function.
 *   - Perform point assignment updates directly at the leaf
 *     and recompute all ancestors until reaching the root.
 *   - Process inclusive range queries [l, r] using parity:
 *       1. If l is odd (right child), collect tree[l]
 *          and increment l.
 *       2. If r is even (left child), collect tree[r]
 *          and decrement r.
 *       3. Move both boundaries to their parents.
 *   - Maintain two accumulators for the collected segments
 *     and merge them to obtain the final range sum.
 *
 * Key Observations:
 *   - Nodes [N, 2*N-1] represent leaf nodes.
 *   - Nodes [1, N-1] represent internal nodes.
 *   - For non-root nodes:
 *       Even index -> Left child.
 *       Odd index  -> Right child.
 *   - The parent of node i is floor(i / 2).
 *   - Point updates stop at the root (index 1).
 *   - At most two segments are collected per query iteration.
 *   - No power-of-two padding is required.
 *   - Addition is associative and commutative, so the order
 *     of accumulation does not affect the range sum.
 *   - Zero is the identity element of addition.
 *   - Unlike static prefix sums, iterative segment trees
 *     support interleaved updates and queries efficiently.
 *   - Iterative implementation avoids recursion overhead
 *     and requires only 2*N allocated tree elements.
 *
 * Complexity:
 *   - Build: O(N)
 *   - Point Update: O(log N)
 *   - Range Query: O(log N)
 *   - Total Time: O(N + Q log N)
 *   - Space: O(N)
 *   - Auxiliary Space per Operation: O(1)
 *
 * Implementation:
 *   - 1-indexed original array.
 *   - Compact iterative segment tree with 2*N storage.
 *   - Bottom-up construction and updates.
 *   - Inclusive range queries [l, r].
 *   - Parity-based boundary traversal.
 *   - Addition as the merge function.
 *   - Zero as the identity element.
 *   - 64-bit integers to prevent integer overflow.
 */

 

// iterative segment tree (bottom up)
struct SegTree{
    ll n; 
    vector<ll> tree;
    SegTree(ll n) : n(n), tree(2 * n, 0){}; // identity value 0 for sum segment tree

    // merge function
    ll merge(ll a, ll b){
        return a + b;
    }

    // Build: O(N)
    void build(const vector<ll> &a){
        // Index from n to 2 * n - 1 of segment tree is the leaf node
        for(ll i = 1; i <= n; i++){
            tree[n + i - 1] = a[i];
        }

        // Index from 1 to n - 1 is for the internal nodes of the segment tree
        for(ll i = n - 1; i >= 1; i--){
            tree[i] = merge(tree[2 * i], tree[2 * i + 1]);
        }
    }

    // Update: O(log(N))
    void update(ll pos, ll val){
        // convert to the index of the segment tree
        pos += n - 1;
        tree[pos] = val;

        // update ancestors
        while(pos > 1){
            pos /= 2;
            tree[pos] = merge(tree[2 * pos], tree[2 * pos + 1]);
        }
    }

    // Query: O(log(N))
    ll query(ll l, ll r){
        // convert to the index of the segment tree
        l += n - 1;
        r += n - 1;
        ll left = 0;
        ll right = 0;
        while(l <= r){
            // case 1: left boundary is a right child
            if(l % 2 == 1){
                left += tree[l];
                l++;
            }

            // case 2: right boundary is a left child
            if(r % 2 == 0){
                right += tree[r];
                r--;
            }

            // Move to parents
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
    for(ll i = 1; i <= n; i++) cin >> a[i];

    SegTree sg(n);
    sg.build(a);

    while(q--){
        ll type; cin >> type;
        if(type == 1){
            ll k, u; cin >> k >> u;
            sg.update(k, u);
        }
        else{
            ll a, b; cin >> a >> b;
            cout << sg.query(a, b) << "\n";
        }
    }
}

