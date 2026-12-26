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
 * Problem: Increasing Subsequence II
 * Platform: CSES Problem Set
 * Problem ID: 1748
 * Category: Dynamic Programming
 * Link: https://cses.fi/problemset/task/1748
 *
 * Topics:
 *   - Dynamic Programming
 *   - Fenwick Tree (Binary Indexed Tree - BIT)
 *   - Coordinate Compression
 *   - Increasing Subsequence Counting
 *   - DP Transition Optimization
 *   - Prefix Sum
 *   - Modular Arithmetic
 *
 * DP State:
 *   dp[i] = number of strictly increasing subsequences
 *           ending at position i.
 *
 * DP Recurrence:
 *   dp[i] = 1 + sum(dp[j])
 *   for all j < i and a[j] < a[i].
 *
 *   The additional 1 represents the singleton subsequence
 *   containing only a[i].
 *
 *   Final Answer:
 *       ans = sum(dp[i]) for all positions i.
 *
 * Approach:
 *   1. Compress all array values into 1-indexed ranks while
 *      preserving their relative ordering.
 *
 *   2. Maintain a Fenwick Tree over the compressed value domain.
 *      Instead of storing ordinary frequencies, the Fenwick Tree
 *      maintains the accumulated DP contributions at each rank.
 *
 *   3. Traverse the original array from left to right.
 *      For each element:
 *        - Retrieve its compressed rank.
 *        - Query the prefix sum up to rank - 1.
 *        - Calculate cur = (1 + prefix(rank - 1)) % MOD.
 *        - Accumulate cur into the final answer.
 *        - Update the Fenwick Tree at rank by adding cur.
 *
 *   4. Output the total number of increasing subsequences
 *      modulo 1e9 + 7.
 *
 * Key Observations:
 *   - Every non-empty increasing subsequence has exactly one
 *     ending position, so summing all DP states avoids double counting.
 *
 *   - Processing elements from left to right guarantees j < i.
 *
 *   - Querying prefix(rank - 1) guarantees a[j] < a[i].
 *     Equal values cannot extend each other's subsequences.
 *
 *   - Equal values share the same compressed rank, but their
 *     individual DP contributions are accumulated separately.
 *
 *   - The Fenwick Tree stores DP contributions rather than
 *     ordinary element frequencies.
 *
 *   - Query before update ensures that only previously
 *     processed elements contribute to the current DP state.
 *
 *   - No explicit DP array is required because all necessary
 *     contributions are maintained by the Fenwick Tree.
 *
 *   - Fenwick Tree optimization reduces the naive O(N^2)
 *     DP transition to O(log N) per element.
 *
 * Complexity:
 *   - Coordinate Compression: O(N log N)
 *   - DP Transition: O(log N) per element
 *   - Fenwick Tree Update: O(log N) per element
 *   - Total Time: O(N log N)
 *   - Space: O(N)
 */


 
// Fenwick Tree
struct Fenwick{
    ll n;
    vector<ll> tree;
    Fenwick(ll n) : n(n), tree(n + 1, 0){};

    // update: log N
    void update(ll i, ll val){
        for(; i <= n; i += i & -i){
            tree[i] = (tree[i] + val) % MOD;
        }
    }

    // prefix sum: log N
    ll prefix(ll i){
        ll res = 0;
        for(; i > 0; i -= i & -i){
            res = (res + tree[i]) % MOD;
        }
        return res;
    }

    // query: log N
    ll query(ll l, ll r){
        return prefix(r) - prefix(l - 1);
    }
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // DP + Fenwick Optimization
    // DP Observation: for a position a[i], we have 2 choices:
    // - Create a new subsequence containing only a[i]
    // - Match a[i] with any increasing subsequence ending at a[j] such that j < i and a[j] < a[i]
    // dp[i]: number of subsequences ending at a[i]
    // Recurrence: dp[i] = 1 + sum(dp[j]) such that j < i and a[j] < a[i]

    // Fenwick Optimization: from N^2 to N log(N)
    // Fenwick now stores the number of subsequences ending at each specific rank
    // Coordinate Compression as a[i] <= 10^9 for Fenwick
    vector<ll> coords;
    for(ll i = 0; i < n; i++) coords.push_back(a[i]);
    sort(coords.begin(), coords.end());
    coords.erase(unique(coords.begin(), coords.end()), coords.end());

    Fenwick fw(coords.size());
    ll ans = 0;

    for(ll i = 0; i < n; i++){
        // Online Processing - Retrieve the compressed coordinates
        ll rank = lower_bound(coords.begin(), coords.end(), a[i]) - coords.begin() + 1;

        // Dp Transition
        ll cur = (1 + fw.prefix(rank - 1)) % MOD;
        ans = (ans + cur) % MOD; // update answer

        // Add all subsequences ending at a[i]
        fw.update(rank, cur);
    }
    cout << ans;

}

