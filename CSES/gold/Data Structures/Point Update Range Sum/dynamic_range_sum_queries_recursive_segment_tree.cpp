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
 *   - Recursive Segment Tree
 *   - Point Assignment Update
 *   - Range Sum Query
 *   - Divide and Conquer
 *   - Merge Function
 *   - Identity Element
 *   - Associativity / Monoid
 *
 * Approach:
 *   - Build a recursive segment tree where each node stores
 *     the sum of its corresponding segment [l, r].
 *   - Recursively divide each segment into two subsegments
 *     and merge their results using addition.
 *   - Perform point assignment updates by traversing from
 *     the root to the corresponding leaf and recomputing
 *     all ancestor nodes.
 *   - Process range queries using three overlap conditions:
 *       1. No overlap: return 0 (identity element).
 *       2. Complete overlap: return tree[node].
 *       3. Partial overlap: recursively query both children
 *          and merge their returned results.
 *
 * Key Observations:
 *   - Static prefix sums require O(N) time per point update,
 *     while segment trees reduce this complexity to O(log N).
 *   - Each node maintains the invariant:
 *         tree[node] = sum(a[l...r]).
 *   - Node indices and segment boundaries must be consistent:
 *         Left child:  2 * node     -> [l, mid]
 *         Right child: 2 * node + 1 -> [mid + 1, r]
 *   - Original array indices and segment tree indices are
 *     different coordinate systems.
 *   - Query boundaries (ql, qr) remain unchanged throughout
 *     recursive calls.
 *   - Build and update merge stored information, whereas
 *     query merges returned information.
 *   - Range queries do not modify the segment tree.
 *   - The same segment tree structure can support different
 *     operations by changing the merge function and identity.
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
 *   - 1-indexed original array and segment tree.
 *   - Recursive top-down traversal.
 *   - Segment tree storage of size 4 * N.
 *   - Inclusive range queries [l, r].
 *   - Addition as the merge function.
 *   - Zero as the identity element.
 *   - Function overloading for wrapper functions.
 *   - 64-bit integers to prevent integer overflow.
 */



// recursive segment tree (top down)
struct SegTree{
    ll n; 
    vector<ll> tree;
    SegTree(ll n) : n(n), tree(4 * n, 0){}; // identity value 0 for sum range query

    ll merge(ll a, ll b){ // merge function 
        return a + b;
    }

    // Build: O(N)
    void build(ll node, ll l, ll r, const vector<ll> &a){
        if(l == r){ // Base case
            tree[node] = a[l];
            return;
        }

        ll mid = l + (r - l) / 2;
        build(2 * node, l, mid, a); // left subtree
        build(2 * node + 1, mid + 1, r, a); // right subtree
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    // Update: O(log N)
    void update(ll node, ll l, ll r, ll pos, ll val){
        if(l == r){ // Base case
            tree[node] = val;
            return;
        }

        ll mid = l + (r - l) / 2;
        if(pos <= mid) update(2 * node, l, mid, pos, val);
        else update(2 * node + 1, mid + 1, r, pos, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    // Query: O(log N)
    ll query(ll node, ll l, ll r, ll ql, ll qr){
        // case 1: Non overlap
        if(r < ql || l > qr) return 0;
        
        // case 2: fully overlap
        if(r <= qr && l >= ql) return tree[node];

        // case 3: partially overlap -> continue to divide
        ll mid = l + (r - l) / 2;
        ll left = query(2 * node, l, mid, ql, qr);
        ll right = query(2 * node + 1, mid + 1, r, ql, qr);
        return merge(left, right);
    }

    // Wrapper Function
    void build(const vector<ll> &a){
        build(1, 1, n, a);
    }

    void update(ll pos, ll val){
        update(1, 1, n, pos, val);
    }

    ll query(ll l, ll r){
        return query(1, 1, n, l, r);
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

