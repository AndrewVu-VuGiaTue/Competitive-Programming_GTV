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
 * Problem: Distinct Values Queries
 * Platform: CSES Problem Set
 * Problem ID: 1734
 * Category: Range Queries
 * Link: https://cses.fi/problemset/task/1734
 *
 * Topics:
 *   - Fenwick Tree (Binary Indexed Tree - BIT)
 *   - Offline Query Processing
 *   - Coordinate Compression
 *   - Last Occurrence Tracking
 *   - Right Endpoint Sweep
 *   - Point Addition Update
 *   - Range Sum Query
 *   - Monotonic Pointer
 *   - Amortized Analysis
 *
 * Approach:
 *   1. Compress the original array values into 1-indexed ranks
 *      to efficiently maintain the last_seen array.
 *
 *   2. Store all queries with their original indices and sort
 *      them by their right endpoints in ascending order.
 *
 *   3. Maintain a Fenwick Tree over the original array indices.
 *      Each distinct value contributes exactly 1 at its
 *      latest occurrence within the processed prefix.
 *
 *   4. Use a monotonic pointer to extend the processed prefix
 *      until reaching the right endpoint of the current query.
 *
 *   5. When processing a new element:
 *        - Remove its previous occurrence's contribution
 *          if the value has already appeared.
 *        - Activate its latest occurrence.
 *        - Update last_seen[rank].
 *
 *   6. Answer each query [l, r] using:
 *        ans = prefix(r) - prefix(l - 1).
 *
 *   7. Output the answers in their original query order.
 *
 * Key Observations:
 *   - A distinct value appears in [l, r] if and only if
 *     its latest occurrence within prefix [1, r]
 *     lies inside [l, r].
 *
 *   - Maintaining only the latest occurrence of each value
 *     prevents duplicate contributions.
 *
 *   - Coordinate compression is used for last_seen tracking,
 *     not for indexing the Fenwick Tree.
 *
 *   - The Fenwick Tree operates on the original index domain,
 *     while last_seen operates on the compressed value domain.
 *
 *   - Sorting queries by their right endpoints allows the
 *     pointer to move monotonically without rollback.
 *
 *   - No explicit maintenance of the left endpoint is needed.
 *     Fenwick range queries automatically exclude contributions
 *     located before l.
 *
 *   - Each array position is activated exactly once and
 *     deactivated at most once.
 *
 *   - This transforms Range Distinct Counting into a standard
 *     Point Update + Range Sum Query problem.
 *
 * Complexity:
 *   - Coordinate Compression: O(N log N)
 *   - Sorting Queries: O(Q log Q)
 *   - Total Pointer Movements: O(N)
 *   - Total Fenwick Updates: O(N log N)
 *   - Answering Queries: O(Q log N)
 *
 *   - Total Time:
 *       O(N log N + Q log Q + Q log N)
 *       = O((N + Q) log(N + Q))
 *
 *   - Space: O(N + Q)
 */


 
// Fenwick Tree
struct Fenwick{
    ll n; 
    vector<ll> tree;
    Fenwick(ll n) : n(n), tree(n + 1, 0){};
    
    // Update: log N
    void update(ll i, ll val){
        for(; i <= n; i += i & -i) tree[i] += val;
    }

    // Prefix Sum: log N
    ll prefix(ll i){
        ll res = 0;
        for(; i > 0; i -= i & -i) res += tree[i];
        return res;
    }

    // Query: log N
    ll query(ll l, ll r){
        return prefix(r) - prefix(l - 1);
    }
};

// Contain information about the query after sorted for Offline Processing
struct Query{
    ll l, r;
    ll pos;
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    vector<ll> a(n + 1);
    for(ll i = 1; i <= n; i++) cin >> a[i];

    // Observation: Number of distinct values in [l, r] interval
    // -> Use a last_seen array + Fenwick Tree to dynamically track the contribution of value a[i]
    // if it is in current interval fw.update(i, 1) -> when outside the interval fw.update(i, -1)
    Fenwick fw(n);

    // Observation: As the values stored in Fenwick Tree and their contribution depends on the right endpoint of the interval
    // (right endpoint expansion determines the contribution of values)
    // -> Offline Processing for Query, sorted in ascending order of right endpoint
    vector<Query> queries(q);
    for(ll i = 0; i < q; i++){
        ll a, b; cin >> a >> b;
        queries[i] = {a, b, i};
    }
    sort(queries.begin(), queries.end(), [](const Query &a, const Query &b){
        return a.r < b.r;
    });

    // As a[i] <= 10^9 -> Coordinate Compression for last_seen array
    vector<ll> coords = a;
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());
    for(ll i = 1; i <= n; i++){
        a[i] = lower_bound(coords.begin(), coords.end(), a[i]) - coords.begin() + 1; // mapping 1-indexed
    }
    vector<ll> last_seen(coords.size() + 1, -1);

    // Start processing
    vector<ll> ans(q, -INF);
    ll ptr = 0; // use a ptr to keep track the contribution of values in Fenwick as right endpoint expands
    for(auto &qr : queries){
        ll l = qr.l, r = qr. r, idx = qr.pos;

        // Extend the prefix to r
        while(ptr < r){
            ptr++;
            ll rank = a[ptr];

            // Remove the previous occurrence
            if(last_seen[rank] != -1) fw.update(last_seen[rank], -1);
            
            // Activate the latest occurrence
            fw.update(ptr, 1);

            // Maintain the latest position of this value
            last_seen[rank] = ptr;
        }
        // Update answer ~ Number of distinct values in [l, r]
        ans[idx] = fw.query(l, r);
    }
    for(ll i = 0; i < q; i++) cout << ans[i] << "\n";

}

