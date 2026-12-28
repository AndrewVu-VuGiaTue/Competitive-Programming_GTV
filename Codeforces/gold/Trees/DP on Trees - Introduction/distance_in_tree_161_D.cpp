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
 * Problem: D - Distance in Tree
 * Contest: VK Cup 2012 Round 1
 * Rating: 1800
 * Link: https://codeforces.com/contest/161/problem/D
 *
 * Topics:
 *   - Dynamic Programming on Trees
 *   - Counting DP
 *   - Lowest Common Ancestor (LCA)
 *   - Path Counting
 *   - Distance Frequency Counting
 *   - Incremental Subtree Merging
 *   - Depth-First Search (DFS)
 *   - Postorder Traversal
 *   - Multiplication Principle
 *   - Query Before Update
 *   - Recursive Lambda
 *
 * Approach:
 *   Root the tree at node 1 and define:
 *
 *   dp[u][d]: Number of vertices in the subtree of u
 *             whose distance from u is exactly d.
 *
 * Base Case:
 *   dp[u][0] = 1, since u is at distance 0 from itself.
 *
 * DP Transition:
 *   dp[u][d] += dp[v][d - 1]
 *   for every child v of u and 1 <= d <= K.
 *
 * Key Observations:
 *   - Running DFS from every vertex requires O(N^2)
 *     time, which is infeasible for N <= 50000.
 *
 *   - Since K <= 500, maintain distance frequencies
 *     to achieve O(NK) complexity.
 *
 *   - Every pair of vertices has a unique LCA.
 *     Count each valid pair at its LCA to avoid
 *     double counting.
 *
 *   - Process and merge child subtrees incrementally.
 *     Before merging a child v into u:
 *
 *       dp[u][d]: Distance frequency of vertices in
 *                 previously processed subtrees,
 *                 including u itself.
 *
 *       dp[v][j]: Distance frequency of vertices in
 *                 the new child subtree.
 *
 *   - For vertices x and y from these two groups:
 *
 *       dist(x, y) = d + 1 + j = K
 *       j = K - 1 - d
 *
 * Contribution Counting:
 *   ans += dp[u][d] * dp[v][K - 1 - d]
 *   for every 0 <= d < K.
 *
 * Subtree Merging:
 *   After counting all new valid pairs:
 *
 *     dp[u][d] += dp[v][d - 1]
 *     for every 1 <= d <= K.
 *
 *   The additional edge (u, v) shifts every distance
 *   from the child subtree by exactly one.
 *
 * Important:
 *   Always count contributions BEFORE merging.
 *   Merging first would allow pairs from the same
 *   child subtree to be incorrectly counted again.
 *
 *   Each unordered pair is counted exactly once,
 *   when its second endpoint's subtree is merged
 *   at their LCA.
 *
 * Answer:
 *   ans
 *
 * Time Complexity:  O(NK)
 * Space Complexity: O(NK)
 */



int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vector<vector<ll>> adj(n + 1);
    for(ll i = 0; i < n - 1; i++){
        ll a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Observation: N times DFS -> 2.5 * 10 ^ 9 -> can be TLE
    // -> N * K = 2.5 * 10 ^ 7

    // Observation: Define dp[u][d] as the number of nodes in subtree rooted at u
    // that have a distance to u equals d
    // Base case: dp[u][0] = 1 (of course, is u)
    // Supposing that v is a child from u: 
    // dp[u][d] = sum(dp[v][d - 1])

    // Observation: Aforementioned transiton only works within the subtree
    // -> there can be a node located outside the subtree giving the distance of d with a node in that subtree
    // For example: u has 2 children a, b. a has a child x -> dist(x. b) = dist(x, u) + dist(u, b) = 2 + 1 = 3
    // -> shifting perspective to LCA (Lowest Common Ancestor)

    // Observation: Subtree Merging
    // Supposing that v is a child from u, the subtree rooted at v has not been aggregated into u yet
    // Define: dp[u][d] is the number of nodes having distance to u of d from already processed subtree
    // dp[v][j] is the number of nodes having distance to v of j from a new subtree which is about to be merged
    // Provided that x is from already processed subtree and y is from new subtree
    // dist(x, y) = K -> d + j + 1 = K -> j = K - 1 - d
    // Contribution when we merge a new subtree: sum(dp[u][d] * dp[v][K - 1 - d]) such that d is from 0 to K - 1

    // DFS to query the answer first, then merge the subtree (update)
    vector<vector<ll>> dp(n + 1, vector<ll>(501, 0));
    ll ans = 0;
    auto dfs = [&](auto&& self, ll u, ll parent) -> void{
        dp[u][0] = 1; // itself
        for(auto v : adj[u]){
            if(v == parent) continue;

            // Go to child first
            self(self, v, u);

            // Step 1: count valid pairs of the new subtree before merged
            for(ll d = 0; d < k; d++) ans += dp[u][d] * dp[v][k - 1 - d];
            
            // Step 2: merge subtree
            for(ll d = 1; d <= k; d++) dp[u][d] += dp[v][d - 1];
        }
    };

    dfs(dfs, 1, 0);
    cout << ans;
}

