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
 * Problem: Tree Distances I
 * Source: CSES Problem Set
 * Category: Tree Algorithms
 * Link: https://cses.fi/problemset/task/1132
 *
 * Topics:
 *   - Tree DP
 *   - Rerooting DP (Solving for All Roots)
 *   - Depth-First Search (DFS)
 *   - Bottom-up DP
 *   - Top-down DP
 *   - Largest and Second-Largest Contributions
 *
 * Approach:
 *   - Arbitrarily root the tree at node 1.
 *   - Define f[u] as the maximum distance from u to a node
 *     inside the subtree rooted at u.
 *   - Define g[u] as the maximum distance from u to a node
 *     outside the subtree rooted at u.
 *   - Define h[u] as the second-largest downward contribution
 *     from a distinct child branch, or 0 if none exists.
 *   - Maintain best_child[u] to identify the child contributing
 *     to f[u].
 *
 *   DFS 1 (Bottom-up DP):
 *     f[u] = max(f[v] + 1) for every child v of u.
 *     Maintain the two largest contributions in f[u] and h[u].
 *
 *   DFS 2 (Top-down DP):
 *     For every child v of u:
 *       If v == best_child[u]:
 *         g[v] = max(g[u], h[u]) + 1.
 *       Otherwise:
 *         g[v] = max(g[u], f[u]) + 1.
 *
 *   Final Answer:
 *     ans[u] = max(f[u], g[u]) for every node u.
 *
 * Key Observation:
 *   When propagating information from a parent to a child,
 *   exclude the contribution of that child's own subtree.
 *   Maintaining the two largest contributions allows this
 *   exclusion to be performed in O(1) per transition,
 *   reducing the overall complexity from O(N^2) to O(N).
 *
 * Time Complexity:  O(N)
 * Space Complexity: O(N)
 */

 

vector<ll> adj[MAX_N];
ll f[MAX_N], g[MAX_N], h[MAX_N];
ll best_child[MAX_N];
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    for(ll i = 0; i < n - 1; i++){
        ll a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Observation: For node u, define:
    // - f[u]: furthest distance from u to a node in the subtree rooted at u
    // - g[u]: furthest distance from u to a node outside the subtree rooted at u 
    // -> ans[u] = max(f[u], g[u])

    // Handling f[u]: bottom-up DP
    // Base case: f[v] = 0 if v is the leaf
    // f[u] = 1 + max(f[v]) such that v is every child of u
    // 1 deonotes an edge from u -> v

    // Handling g[u]: top-down DP
    // Supposing that v is a child from u. When we want to calculate g[v],
    // we need to go from node v to outside of its subtree (rooted at v)
    // -> must cross the parent[u]
    // case 1: go outside the subtree of parent[u] -> g[v] = 1 + g[u]
    // * v -> u -> farthest node outside subtree rooted at u
    // case 2: go to a subtree of a sibling w
    // * v -> u -> w -> farthest node inside the subtreee rooted at w
    // -> g[v] = 1 (edge from v to u) + 1 (edge from u to w) + f[w] = f[w] + 2
    // In sum: g[v] = max(g[u] + 1, max(f[w]) + 2) such that w is a child from u, w != v

    // Observation: for a child v, if iterating through sibiling to w find f[w] max
    // -> O(N^2) -> TLE
    // Define:
    // h[u]: second-largest contribution
    // best_child[u]: determine which child contribute to f[u] to avoid mis-transitioning
    // Provided that v contributes to f[u] -> g[v] = max(g[u], h[u]) + 1
    // Otherwise, g[v] = max(g[u], f[u]) + 1
    // +1 as f[u] and h[u] have already counted the contribution from edge u to its children

    // dfs1 to handle bottom-up DP
    auto dfs1 = [&](auto&& self, ll u, ll parent) -> void{
        f[u] = h[u] = 0;
        best_child[u] = -1;
        for(auto v : adj[u]){
            if(v == parent) continue;

            // Go to child first
            self(self, v, u);

            // Transition
            ll contribution = f[v] + 1;
            if(contribution > f[u]){
                h[u] = f[u];
                f[u] = contribution;
                best_child[u] = v;
            }
            else h[u] = max(h[u], contribution);
        }
    };

    // dfs2 to handle top-down DP
    auto dfs2 = [&](auto&& self, ll u, ll parent) -> void{
        for(auto v : adj[u]){
            if(v == parent) continue;
            
            // Check if v is the best child of u
            if(v == best_child[u]) g[v] = max(g[u], h[u]) + 1;
            else g[v] = max(g[u], f[u]) + 1;
            
            // Update all the information of parent. Then going to child
            self(self, v, u); 
        }
    };

    // dfs1 first to get the f[u]
    dfs1(dfs1, 1, 0);

    // dfs2
    g[1] = 0; // Base case: no node exists outside the root's subtree
    dfs2(dfs2, 1, 0);

    for(ll i = 1; i <= n; i++) cout << max(f[i], g[i]) << " ";

}

