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
 *   - Recursive Segment Tree
 *   - Point Update
 *   - Range Minimum Query (RMQ)
 *   - Divide and Conquer
 *   - Merge Function
 *   - Identity Element
 *   - Associativity / Monoid
 *
 * Approach:
 *   - Build a recursive segment tree where each node stores
 *     the minimum value of its corresponding segment [l, r].
 *   - Merge two child nodes using min(left, right).
 *   - Perform point assignment updates by traversing from
 *     the root to the corresponding leaf and recomputing
 *     the values of its ancestors.
 *   - Handle range queries using three overlap conditions:
 *       1. No overlap: return INF (identity element).
 *       2. Complete overlap: return tree[node].
 *       3. Partial overlap: recursively query both children
 *          and merge their returned results.
 *
 * Key Observations:
 *   - Unlike static prefix sums, segment trees efficiently
 *     support interleaved updates and range queries.
 *   - Only O(log N) nodes are updated per point assignment.
 *   - At most two partially overlapping nodes exist at
 *     each depth during a range query.
 *   - Build and update merge stored node values, whereas
 *     query merges returned values without modifying the tree.
 *   - Changing the merge function and identity element
 *     allows the same structure to support other operations
 *     such as sum, maximum, GCD, and XOR.
 *
 * Complexity:
 *   - Build: O(N)
 *   - Point Update: O(log N)
 *   - Range Query: O(log N)
 *   - Total Time: O(N + Q log N)
 *   - Space: O(N)
 *   - Recursion Stack: O(log N)
 *
 * Implementation:
 *   - 1-indexed array and segment tree.
 *   - Recursive implementation with 4 * N allocated nodes.
 *   - Function overloading for wrapper functions.
 *   - INF as the identity element for minimum queries.
 */



// recursive segment tree
struct SegTree{
    ll n;
    vector<ll> tree; // used to label each segment of the tree
    SegTree(ll n) : n(n), tree(4 * n, INF){}; // the problem requires min value in range [l, r]

    ll merge(ll a, ll b){
        return min(a, b); // merge function for segment tree with INF as "identity value"
    }

    // build: O(N)
    void build(ll node, ll l, ll r, const vector<ll> &a){
        if(l == r){ // base case
            tree[node] = a[l];
            return;
        }    
        ll mid = l + (r - l) / 2;
        build(2 * node, l, mid, a);
        build(2 * node + 1, mid + 1, r, a);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    // point update: O(log N)
    void update(ll node, ll l, ll r, ll pos, ll val){
        if(l == r){
            tree[node] = val;
            return;
        }

        ll mid = l + (r - l) / 2;
        // Belong to left or right subtree
        if(pos <= mid) update(2 * node, l, mid, pos, val);
        else update(2 * node + 1, mid + 1, r, pos, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    // range query: O(log N)
    ll query(ll node, ll l, ll r, ll ql, ll qr){
        // Case 1: Non over-lap segment
        if(r < ql || l > qr) return INF; // identity element
        
        // Case 2: Fully over-lap segment
        if(r <= qr && l >= ql) return tree[node];

        // Case 3: Partial over-lap segment -> continue to divine into smaller segments
        ll mid = l + (r - l) / 2;
        ll left = query(2 * node, l, mid, ql, qr);
        ll right = query(2 * node + 1, mid + 1, r, ql, qr);
        return merge(left, right);
    }

    // Wrapper Functions
    void build(const vector<ll> &a){
        build(1, 1, n, a);
    }

    void update(ll pos, ll val){
        update(1, 1, n, pos, val);
    }

    ll query(ll ql, ll qr){
        return query(1, 1, n, ql, qr);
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

