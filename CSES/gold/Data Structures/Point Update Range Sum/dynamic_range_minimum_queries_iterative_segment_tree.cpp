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
 * Problem: Dynamic Range Minimum Queries
 * Platform: CSES Problem Set
 * Problem ID: 1649
 * Category: Range Queries
 * Link: https://cses.fi/problemset/task/1649
 *
 * Topics:
 *   - Segment Tree
 *   - Iterative Segment Tree
 *   - Point Update
 *   - Range Minimum Query (RMQ)
 *   - Bottom-up Construction
 *   - Index Manipulation
 *   - Merge Function
 *   - Identity Element
 *   - Associativity / Monoid
 *
 * Approach:
 *   - Construct an iterative segment tree using a compact
 *     array of size 2 * N.
 *   - Map each original element a[i] to tree[i + N - 1].
 *   - Build internal nodes from bottom to top by merging
 *     their two children using min(left, right).
 *   - Perform point assignment updates directly at the leaf,
 *     then recompute all ancestors until reaching the root.
 *   - Process range queries using two boundaries:
 *       1. If l is odd (right child), include tree[l]
 *          and increment l.
 *       2. If r is even (left child), include tree[r]
 *          and decrement r.
 *       3. Move both boundaries to their parents.
 *   - Maintain two accumulators to preserve the original
 *     order of segments during the query.
 *
 * Key Observations:
 *   - Nodes [N, 2*N-1] represent leaf nodes.
 *   - Nodes [1, N-1] represent internal nodes.
 *   - For any non-root node, an even index represents a
 *     left child, while an odd index represents a right child.
 *   - At most two segments are collected at each iteration
 *     during a range query.
 *   - No power-of-two padding is required for this approach.
 *   - Two accumulators allow the range query template to
 *     support associative, non-commutative merge operations.
 *   - Iterative implementation avoids recursion overhead
 *     and reduces allocated tree storage from 4*N to 2*N.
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
 *   - Inclusive range query [l, r].
 *   - Bottom-up construction and updates.
 *   - Parity-based range traversal.
 *   - Dual accumulators for order-preserving queries.
 *   - INF as the identity element for minimum queries.
 */



// iterative segment tree
struct SegTree{
    ll n; 
    vector<ll> tree;
    SegTree(ll n) : n(n), tree(2 * n, INF){};

    ll merge(ll a, ll b){ 
        return min(a, b); // merge function for min segment tree with INF as "identity value"
    }

    void build(const vector<ll> &a){ // Building segment tree from leaf (bottom up)
        // nodes from n to 2 * n - 1 are leaves
        // the rest is from 1 to n - 1 is parents with 1 as the root
        for(ll i = 1; i <= n; i++) tree[i + n - 1] = a[i];

        for(ll i = n - 1; i > 0; i--) tree[i] = merge(tree[2 * i], tree[2 * i + 1]);
    }

    void update(ll pos, ll val){
        // Convert into the leaf coordinate of the segment tree
        pos += n - 1;
        tree[pos] = val;

        // recompute all ancestors
        while(pos > 1){
            pos /= 2;
            tree[pos] = merge(tree[2 * pos], tree[2 * pos + 1]);
        }
    }

    ll query(ll l, ll r){
        // Convert into the index of the segment tree
        l += n - 1;
        r += n - 1;
    
        // 2 * i: even index -> belonging to left subtree
        // 2 * + 1: odd index -> belonging to right subtree

        // Case 1: l belonging to the right subtree -> take the value of that subtree
        // and increase l. Cannot take the parent of l as it includes elements outside the queries (l-1, ...)
        // Case 2: The same goes with r and left subtree
        ll left = INF; // Identity element
        ll right = INF; // Identity element
        while(l <= r){
            // case 1: left boundary is a right child
            if(l % 2 == 1){
                left = merge(left, tree[l]);
                l++;
            }

            // case 2: right boundary is a left child
            if(r % 2 == 0){
                right = merge(tree[r], right);
                r--;
            }

            // Move to parents
            l /= 2; 
            r /= 2;
        }
        return merge(left, right);
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    vector<ll> a(n + 1); // 1 index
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

