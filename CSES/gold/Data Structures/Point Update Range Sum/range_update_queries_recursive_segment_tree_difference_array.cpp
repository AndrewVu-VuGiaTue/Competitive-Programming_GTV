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
 *   - Recursive Segment Tree
 *   - Difference Array
 *   - Range Addition Update
 *   - Point Query
 *   - Range Update Point Query (RUPQ)
 *   - Dynamic Prefix Sum
 *   - Divide and Conquer
 *   - Problem Transformation
 *
 * Approach:
 *   - Construct the difference array of the original array:
 *         diff[i] = a[i] - a[i - 1].
 *   - Build a recursive segment tree over the difference
 *     array using addition as the merge function.
 *   - Transform each range addition update on [l, r]
 *     into two point addition updates:
 *         diff[l] += u;
 *         diff[r + 1] -= u;
 *   - Apply these updates directly to the segment tree:
 *         sg.update(l, u);
 *         sg.update(r + 1, -u);
 *   - Recover the current value at position k by querying
 *     the prefix sum of the difference array:
 *         a[k] = sg.query(1, k).
 *
 * Key Observations:
 *   - The prefix sum of a difference array reconstructs
 *     the corresponding original array value.
 *   - Range Addition Update is transformed into two
 *     Point Addition Updates.
 *   - Point Query is transformed into a Prefix Sum Query.
 *   - Each segment tree node maintains the invariant:
 *         tree[node] = sum(diff[l...r]).
 *   - Point updates use addition instead of assignment:
 *         tree[node] += val.
 *   - Ancestor nodes are recomputed after each point update.
 *   - Range queries follow three overlap conditions:
 *       1. No overlap: return 0.
 *       2. Complete overlap: return tree[node].
 *       3. Partial overlap: recursively query both children
 *          and merge their returned results.
 *   - An additional sentinel position at N + 1 eliminates
 *     boundary checks for range updates ending at N.
 *   - Lazy propagation is not required after transforming
 *     range updates into point updates on the difference array.
 *   - The same range sum segment tree template can be reused
 *     by changing point assignment into point addition.
 *
 * Complexity:
 *   - Build Difference Array: O(N)
 *   - Build Segment Tree: O(N)
 *   - Range Addition Update: O(log N)
 *   - Point Query: O(log N)
 *   - Total Time: O(N + Q log N)
 *   - Space: O(N)
 *   - Recursion Stack: O(log N)
 *
 * Implementation:
 *   - 1-indexed original array and difference array.
 *   - Recursive segment tree (top-down traversal).
 *   - Logical tree size of N + 1, including sentinel.
 *   - Segment tree storage of size 4 * (N + 1).
 *   - Addition as the merge function.
 *   - Zero as the identity element.
 *   - Two boundary updates per range addition.
 *   - Inclusive prefix sum queries [1, k].
 *   - Function overloading for wrapper functions.
 *   - 64-bit integers to prevent integer overflow.
 */


 
// Recursive Segment Tree
struct Segtree{
    ll n; 
    vector<ll> tree;
    Segtree(ll n) : n(n), tree(4 * n, 0){};

    // Merge for prefix sum of difference array
    ll merge(ll a, ll b){
        return a + b; 
    }

    // Build: O(N)
    void build(ll node, ll l, ll r, const vector<ll> &a){
        // Base case
        if(l == r){
            tree[node] = a[l];
            return;
        }

        ll mid = l + (r - l) / 2;
        build(2 * node, l, mid, a); // left subtree
        build(2 * node + 1, mid + 1, r, a); // right subtree
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    // Update: log(N)
    void update(ll node, ll l, ll r, ll pos, ll val){
        if(l == r){ // Base case
            tree[node] += val;
            return;
        }

        ll mid = l + (r - l) / 2;
        if(pos <= mid) update(2 * node, l, mid, pos, val);
        else update(2 * node + 1, mid + 1, r, pos, val);
        tree[node] = merge(tree[2 * node], tree[2 * node + 1]);
    }

    // Query: log(N)
    ll query(ll node, ll l, ll r, ll ql, ll qr){ // from perspective of ql, qr
        // Case 1: non-overlap
        if(ql > r || qr < l) return 0;

        // Case 2: fully overlap
        if(ql <= l && qr >= r) return tree[node];
        

        // Case 3: Partially overlap -> continuing dividing
        ll mid = l + (r - l) / 2;
        ll left = query(2 * node, l, mid, ql, qr);
        ll right = query(2 * node + 1, mid + 1, r, ql, qr);
        return merge(left, right);       
    }

    // Wrapper function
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

