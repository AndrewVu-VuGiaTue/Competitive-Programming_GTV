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
 * Problem: Salary Queries
 * Platform: CSES Problem Set
 * Problem ID: 1144
 * Category: Range Queries
 * Link: https://cses.fi/problemset/task/1144
 *
 * Topics:
 *   - Fenwick Tree (Binary Indexed Tree - BIT)
 *   - Offline Coordinate Compression
 *   - Frequency Counting
 *   - Dynamic Multiset
 *   - Point Addition Update
 *   - Range Frequency Query
 *   - Binary Search
 *
 * Approach:
 *   1. Read and store all queries before processing them.
 *   2. Collect all relevant coordinates:
 *        - Initial salaries.
 *        - Future salary values from update queries.
 *        - Both boundaries of range queries.
 *   3. Sort and remove duplicate coordinates.
 *   4. Compress each salary into its corresponding 1-indexed rank.
 *   5. Build a Fenwick Tree over the compressed frequency array.
 *   6. Process queries in their original order:
 *        - Update (! k x):
 *            Remove the contribution of employee k's old salary.
 *            Add the contribution of the new salary.
 *            Update the stored salary rank of employee k.
 *        - Query (? a b):
 *            Find the compressed ranks of both boundaries.
 *            Count salaries within the inclusive range [a, b]
 *            using the difference of two Fenwick prefix sums.
 *
 * Key Observations:
 *   - Coordinate compression preserves relative ordering.
 *   - Equal salaries share the same compressed rank.
 *   - The Fenwick Tree operates on salary ranks, not employee indices.
 *   - Employee indices must remain unchanged throughout all queries.
 *   - Including query boundaries in coordinate compression allows
 *     lower_bound to retrieve their exact compressed ranks.
 *   - Each salary replacement consists of two point additions:
 *     (-1) at the old rank and (+1) at the new rank.
 *   - The total frequency across all ranks always equals N.
 *
 * Complexity:
 *   - Let M be the number of distinct compressed coordinates.
 *   - M <= N + 2Q.
 *   - Coordinate Compression: O((N + Q) log(N + Q))
 *   - Fenwick Tree Construction: O(N log M)
 *   - Point Update: O(log M)
 *   - Range Query: O(log M)
 *   - Total Time: O((N + Q) log(N + Q))
 *   - Space: O(N + Q)
 */


 
// Frequency Fenwick Tree for Coordinate Compression
struct Fenwick{
    ll n;
    vector<ll> tree;
    Fenwick(ll n) : n(n), tree(n + 1){};

    // Update: log(N)
    void update(ll i, ll val){
        for(; i <= n; i += i & -i) tree[i] += val;
    }

    // Prefix sum for frequency counting [1, i]
    ll prefix(ll i){
        ll res = 0;
        for(; i > 0; i -= i & -i) res += tree[i];
        return res;
    }

    // Query: log(N)
    ll query(ll l, ll r){
        return prefix(r) - prefix(l - 1);
    }
};

// struct Query to contain information about queries
struct Query{
    char type;
    ll a, b;
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, q; cin >> n >> q;
    vector<ll> p(n + 1);
    for(ll i = 1; i <= n; i++) cin >> p[i];

    // Using Offline Coordinate Compression
    vector<ll> coords;
    for(ll i = 1; i <= n; i++) coords.push_back(p[i]);
    vector<Query> queries(q);
    for(auto &qr : queries){
        cin >> qr.type >> qr.a >> qr.b;
        if(qr.type == '!'){
            coords.push_back(qr.b);
        }
        else{
            coords.push_back(qr.a);
            coords.push_back(qr.b);
        }
    }
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());

    // getrank function to assign the relative value after Coordinate Compression
    auto getrank = [&](ll x){
        return lower_bound(coords.begin(), coords.end(), x) - coords.begin() + 1; // 1-index for Fenwick Tree
    };

    // Coordinate Compression for original array + Fenwick Tree construction
    Fenwick fw(coords.size());
    for(ll i = 1; i <= n; i++){
        p[i] = getrank(p[i]);
        fw.update(p[i], 1);
    }

    for(auto &qr : queries){
        char type = qr.type; 
        if(type == '!'){
            ll k = qr.a, x = qr.b;
            ll next_rank = getrank(x); // get the compressed coordinate for the update
            fw.update(p[k], -1); // remove old contribution
            fw.update(next_rank, 1); // update new contribution
            p[k] = next_rank; // update the rank
        }
        else{ // query
            ll a = qr.a, b = qr.b;
            ll l = getrank(a); // get the compressed coordinate of a (left boundary)
            ll r = getrank(b); // right boundary

            cout << fw.query(l, r) << "\n";
        }
    }
    
}

