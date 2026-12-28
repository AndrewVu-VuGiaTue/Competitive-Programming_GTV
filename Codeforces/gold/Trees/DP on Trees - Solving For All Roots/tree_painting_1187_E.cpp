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
 * Problem: Tree Painting
 * Contest: Educational Codeforces Round 67 (Rated for Div. 2)
 * Problem: E
 * Difficulty: 2100
 * Link: https://codeforces.com/contest/1187/problem/E
 *
 * Topics:
 *   - Tree DP
 *   - Rerooting DP (Solving for All Roots)
 *   - Subtree Size
 *   - Depth-First Search (DFS)
 *   - Bottom-up DP
 *   - Top-down DP
 *   - Sum-based Rerooting
 *
 * Approach:
 *   - Once the starting node is fixed as the root, the score
 *     obtained from painting each node equals its subtree size.
 *   - The total score is independent of the subsequent valid
 *     painting order.
 *   - Define sz[u] as the subtree size of node u when rooted at 1.
 *   - Define dp[u] as the total score when choosing u as the root.
 *
 *   DFS 1 (Bottom-up DP):
 *     Base case: sz[u] = 1.
 *     Transition: sz[u] += sz[v] for every child v of u.
 *     Initial score: dp[1] = sum(sz[u]) for all nodes u.
 *
 *   DFS 2 (Top-down DP):
 *     When rerooting from parent u to child v:
 *       Old contribution of u: N
 *       Old contribution of v: sz[v]
 *       New contribution of u: N - sz[v]
 *       New contribution of v: N
 *
 *     All other subtree sizes remain unchanged.
 *
 *     Transition:
 *       dp[v] = dp[u] - N - sz[v] + (N - sz[v]) + N
 *             = dp[u] + N - 2 * sz[v]
 *
 *   Final Answer:
 *     ans = max(dp[u]) for all nodes u.
 *
 * Key Observations:
 *   - Moving the root across an edge changes the subtree sizes
 *     of only its two endpoints.
 *   - Each rerooting transition can be performed in O(1)
 *     without recomputing or modifying the original sz array.
 *   - Use long long to prevent integer overflow.
 *
 * Time Complexity:  O(N)
 * Space Complexity: O(N)
 */


 
vector<ll> adj[MAX_N];
vector<ll> sz(MAX_N, 1), dp(MAX_N);
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    for(ll i = 0; i < n - 1; i++){
        ll a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Observation: Supposing that u is the root, DFS from u:
    // Contribution of the leaves is 1 for its parent whenever it is colored
    // sz[u] += sz[v] such that v is every child of u
    // sz means the contribution to the score of node 
    // -> each time a root changes, answer can change -> Rerooting DP
    // -> ans = max(dp[u]) such that dp[u] = sum(sz[u]) (from 1 to n)
    // dp: Total score when the current root is u 
    // => Bottom-up DP

    // Observation: Supposing that u is the root, v is a child of u
    // When we reroot from u to v:
    // Contribution of v now is N | that of u is: N - sz[v] (as u has lost its subtree rooted at v's contribution)
    // Top-down DP:
    // dp[v] = dp[u] - N (old contribution of u) - sz[v] (old contribution of v) + N - sz[v] (new contribution of u) + N (new contribution of v)
    // dp[v] = dp[u] + N - 2 * sz[v]
    // Fixed at root 1 first and propagate to its children for Top-down DP and take the max -> answer

    // dfs1: bottom-up dp
    auto dfs1 = [&](auto&& self, ll u, ll parent) -> void{
        for(auto v : adj[u]){
            if(v == parent) continue;

            // Go to child first
            self(self, v, u);

            // Transition
            sz[u] += sz[v];
        }
    };

    // dfs2: top-down dp
    auto dfs2 = [&](auto&& self, ll u, ll parent) -> void{
        for(auto v : adj[u]){
            if(v == parent) continue;

            // Transition
            dp[v] = dp[u] + n - 2 * sz[v];

            // Go to child after processing the parent
            self(self, v, u);
        }
    };

    // dfs1 first
    dfs1(dfs1, 1, 0); // fixed at root 1 first

    // Calculate dp[1]
    for(ll i = 1; i <= n; i++) dp[1] += sz[i];

    // dfs2 from root 1
    dfs2(dfs2, 1, 0);

    ll ans = 0;
    for(ll u = 1; u <= n; u++) ans = max(ans, dp[u]);
    cout << ans;
}

