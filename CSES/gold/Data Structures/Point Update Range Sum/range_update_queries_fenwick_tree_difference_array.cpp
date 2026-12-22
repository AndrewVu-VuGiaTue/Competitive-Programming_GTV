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
 *   - Fenwick Tree (Binary Indexed Tree - BIT)
 *   - Difference Array
 *   - Dynamic Prefix Sum
 *   - Range Addition Update
 *   - Point Query
 *   - Range Update Point Query (RUPQ)
 *   - Problem Transformation
 *   - Bit Manipulation
 *
 * Approach:
 *   - Construct the difference array of the original array:
 *         diff[i] = a[i] - a[i - 1].
 *   - Build a Fenwick Tree over the difference array
 *     using point addition updates.
 *   - Transform a range addition on [l, r] into two
 *     point additions on the difference array:
 *         diff[l] += u;
 *         diff[r + 1] -= u;
 *   - Apply both point additions to the Fenwick Tree:
 *         fw.update(l, u);
 *         fw.update(r + 1, -u);
 *   - Recover the current value at position k by querying
 *     the prefix sum of the difference array:
 *         a[k] = fw.prefix(k).
 *
 * Key Observations:
 *   - The prefix sum of a difference array reconstructs
 *     the corresponding original array value.
 *   - Range Addition Update can be transformed into
 *     two Point Addition Updates.
 *   - Point Query on the original array can be transformed
 *     into Prefix Sum Query on the difference array.
 *   - A static difference array supports range updates
 *     in O(1), but requires O(N) for an arbitrary point query
 *     in the worst case without additional preprocessing.
 *   - Fenwick Tree maintains dynamic prefix sums, allowing
 *     both operations to run in O(log N).
 *   - The negative update at r + 1 cancels the contribution
 *     outside the updated range.
 *   - An additional sentinel position at N + 1 allows
 *     updates ending at N without boundary checks.
 *   - Lazy propagation is not required because queries
 *     only ask for individual element values.
 *   - The standard Fenwick Tree implementation remains
 *     unchanged; only the underlying data representation
 *     is transformed.
 *
 * Complexity:
 *   - Build Difference Array: O(N)
 *   - Build Fenwick Tree: O(N log N)
 *   - Range Addition Update: O(log N)
 *   - Point Query: O(log N)
 *   - Total Time: O((N + Q) log N)
 *   - Space: O(N)
 *   - Auxiliary Space per Operation: O(1)
 *
 * Implementation:
 *   - 1-indexed original array and difference array.
 *   - Fenwick Tree with logical size N + 1.
 *   - Tree storage of size N + 2, including sentinel.
 *   - Lowbit extraction using i & (-i).
 *   - Two boundary updates per range addition.
 *   - Prefix sum reconstruction for point queries.
 *   - 64-bit integers to prevent integer overflow.
 */

 
struct Fenwick{
    ll n; 
    vector<ll> tree;
    Fenwick(ll n): n(n), tree(n + 1, 0){};

    // update function
    void update(ll i, ll val){
        for(; i <= n; i += i & -i) tree[i] += val;
    }

    // prefix sum
    ll prefix(ll i){
        ll res = 0;
        for(; i > 0; i -= i & -i) res += tree[i];
        return res;
    }

    // query function
    ll query(ll l, ll r){
        return prefix(r) - prefix(l - 1);
    }
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    vector<ll> a(n + 1);
    a[0] = 0;
    for(ll i = 1; i <= n; i++) cin >> a[i]; // 1 index

    // Approach: Fenwick Tree + Difference Array
    
    // Build difference array
    vector<ll> diff(n + 2, 0);
    for(ll i = 1; i <= n; i++) diff[i] = a[i] - a[i - 1];

    // Build Fenwick Tree for prefix sum based on difference array
    // prefix sum of diff[i] from 1 to k = a[k]
    Fenwick fw(n + 1);
    for(ll i = 1; i <= n; i++){
        fw.update(i, diff[i]);
    }

    while(q--){
        ll type; cin >> type;
        if(type == 1){
            ll a, b, u; cin >> a >> b >> u;
            diff[a] += u; diff[b + 1] -= u;
            fw.update(a, u);
            fw.update(b + 1, -u);
        }
        else{
            ll k; cin >> k;
            cout << fw.prefix(k) << "\n";
        }
    }
}

