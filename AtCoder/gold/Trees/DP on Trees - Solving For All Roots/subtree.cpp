#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 998244353;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
using pll = pair<ll,ll>;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
const ll MAX_SZ = 2e5 + 5;
/*
 * Problem: V - Subtree
 * Contest: AtCoder Educational DP Contest
 * Link: https://atcoder.jp/contests/dp/tasks/dp_v
 *
 * Topics:
 *   - Dynamic Programming on Trees
 *   - Rerooting DP (Solving for All Roots)
 *   - Depth-First Search (DFS)
 *   - Bottom-up DP
 *   - Top-down DP
 *   - Product-based Rerooting
 *   - Prefix and Suffix Product
 *   - Modular Arithmetic
 *
 * DP States:
 *   - dp[u]: Number of valid colorings inside subtree(u),
 *            assuming that u is black.
 *   - g[u]: Number of valid colorings outside subtree(u),
 *           assuming that u is black, including the case
 *           where all vertices outside subtree(u) are white.
 *
 * Approach:
 *
 *   DFS 1 (Bottom-up DP):
 *     For every child v of a black vertex u:
 *
 *       Case 1: v is white.
 *         All vertices in subtree(v) must be white.
 *         Contribution = 1.
 *
 *       Case 2: v is black.
 *         Contribution = dp[v].
 *
 *     Since child subtrees are independent:
 *       dp[u] = product(dp[v] + 1) % M
 *
 *     Base case:
 *       dp[leaf] = 1.
 *
 *   DFS 2 (Top-down DP):
 *     When rerooting from parent u to child v:
 *
 *       Case 1: u is white.
 *         All vertices outside subtree(v) must be white.
 *         Contribution = 1.
 *
 *       Case 2: u is black.
 *         Combine contributions from outside subtree(u)
 *         and all sibling subtrees of v.
 *
 *     Transition:
 *       g[v] = 1 + g[u] * product(dp[w] + 1)
 *       where w is a child of u and w != v.
 *
 *     Base case:
 *       g[root] = 1.
 *
 *   Prefix/Suffix Product Optimization:
 *     Let a[i] = dp[child[u][i]] + 1.
 *
 *     prefix[i] = product of a[0 ... i-1].
 *     suffix[i] = product of a[i ... sz-1].
 *
 *     To exclude the contribution of child i:
 *       contribution = prefix[i] * suffix[i+1] % M.
 *
 *     This allows each rerooting transition to be
 *     performed in O(1), without modular division.
 *
 *   Final Answer:
 *     ans[u] = dp[u] * g[u] % M.
 *
 * Key Observations:
 *   - All black vertices must form a connected component.
 *   - Since M is arbitrary, modular inverses are not
 *     guaranteed to exist for every contribution.
 *   - Prefix/Suffix Product avoids modular division entirely.
 *   - The total number of children across all vertices
 *     is N - 1, so preprocessing remains linear.
 *
 * Time Complexity:  O(N)
 * Space Complexity: O(N)
 */



int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m; cin >> n >> m;
    vector<vector<ll>> adj(n + 1);
    for(ll i = 0; i < n - 1; i++){
        ll a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Observation: black vertex can be reached from any other black vertex thorugh
    // only black ones -> all black vertices must belong to the same Connected Component (CC)

    // Observation: Fixed a root at u and u must be painted black
    // Supposing that v is a child of u:
    // -case 1: v is painted white -> subtree rooted at v must be painted white -> +1 contribution
    // -case 2: v is painted black -> can continue to the subtree rooted at v -> +dp[v] contribution
    // Define dp[u] as the number of ways to paint a subtree rooted at u, supposing that u is black
    // -> Recurrence for bottom-up DP: dp[u] = product(dp[v] + 1) such that v is every child of u

    // Observation (Rerooting from u to v): -> remove contribution of v from u -> dp[u] / (dp[v] + 1)
    // However, as the problem requires the answer to be calculated with mod m -> impossible to find modular inverse
    // as m is arbitrary and can not be co-prime
    // Derive the formula when rerooting from u to v:
    // Define g[u] as the contribution outside the subtree rooted at u such that u is black 
    // (including the case that all of the outside part is white)
    // f[u] = dp[u] ~ change in the way of denoting for similarity in definition of previous problems
    // -case 1: u is painted white -> +1 contribution for g[v]
    // -case 2: u is painted black -> + g[u] * product(f[w] + 1) such that w is every child from u, w != v
    // *** product(f[w] + 1) is the contribution of subtree rooted at siblings of v
    // -> Recurrence for top-down DP: g[v] = 1 + g[u] * product(f[w] + 1)
    // -> Answer at root v: ans[v] = f[v] * g[v]

    // Observation: Prefix/Suffix product to calculate the contribution for case 2
    // Define: product without a[i] = prefix[i] * suffix[i + 1]
    // Precompute prefix/suffix product array for all child v of u beforehand
    // a[i] = f[v] + 1 -> removing contribution of v -> prefix[i] * suffix[i + 1]

    // dfs1: bottom-up DP + store children of u
    vector<vector<ll>> child(n + 1);
    vector<ll> dp(n + 1, 1);
    auto dfs1 = [&](auto&& self, ll u, ll parent) -> void{
        dp[u] = 1; // base case

        for(auto v : adj[u]){
            if(v == parent) continue;

            // Go to child first
            self(self, v, u);

            child[u].push_back(v); // storing children
            // Transition
            dp[u] = (dp[u] * (dp[v] + 1) % m) % m;
        }
    };

    // dfs2 : top-down DP + Prefix / Suffix Product
    vector<ll> g(n + 1, 1); // base case g[1] = 1 at root 1 (no nodes outside the subtree rooted at 1)
    auto dfs2 = [&](auto&& self, ll u, ll parent) -> void{
        // Precompute Prefix / Suffix Product 
        ll sz = child[u].size();
        vector<ll> prefix(sz + 1, 1), suffix(sz + 1, 1);
        
        // Prefix
        for(ll i = 0; i < sz; i++) prefix[i + 1] = prefix[i] * (dp[child[u][i]] + 1) % m;

        // Suffix
        for(ll i = sz - 1; i >= 0; i--) suffix[i] = suffix[i + 1] * (dp[child[u][i]] + 1) % m;

        for(ll i = 0; i < sz; i++){
            // remove contribution of v
            ll contribution = prefix[i] * suffix[i + 1] % m;

            auto v = child[u][i];
            // Transition
            g[v] = (1 + g[u] * contribution % m) % m;
            
            // Go to child then
            self(self, v, u);
        }
    };

    dfs1(dfs1, 1, 0);
    dfs2(dfs2, 1, 0);

    // Query answer
    for(ll i = 1; i <= n; i++){
        cout << dp[i] * g[i] % m << "\n";
    }
}

