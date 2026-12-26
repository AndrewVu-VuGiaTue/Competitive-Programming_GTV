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
 * Problem: Tree Matching
 * Problemset: CSES - Tree Algorithms
 * Link: https://cses.fi/problemset/task/1130/
 *
 * Topics:
 *   - Dynamic Programming on Trees
 *   - Graph Theory
 *   - Maximum Matching on Trees
 *   - Depth-First Search (DFS)
 *   - Postorder Traversal
 *   - Subtree Decomposition
 *   - Contribution Replacement
 *   - Recursive Lambda
 *
 * Approach:
 *   Root the tree at node 1 and define two DP states:
 *
 *   dp[u][0]: Maximum matching in the subtree of u
 *             when u is matched with none of its children.
 *
 *   dp[u][1]: Maximum matching in the subtree of u
 *             when u is matched with exactly one child.
 *
 *   Base Cases:
 *     dp[u][0] = 0
 *     dp[u][1] = -INF
 *
 *   Transitions:
 *     dp[u][0] = sum(max(dp[v][0], dp[v][1]))
 *                for every child v of u.
 *
 *     dp[u][1] = max(
 *         dp[u][0] + 1 + dp[v][0]
 *         - max(dp[v][0], dp[v][1])
 *     ) for every child v of u.
 *
 * Key Observation:
 *   When matching u with a child v, v cannot be matched
 *   with any of its own children.
 *
 *   Instead of recomputing the contributions of all other
 *   children, reuse dp[u][0] as the baseline, remove the
 *   original contribution of v, and replace it with
 *   dp[v][0] + 1.
 *
 *   This reduces the transition from quadratic to linear
 *   in the number of children of each node.
 *
 *   Process children before their parent using postorder
 *   DFS to ensure all required DP states are available.
 *
 * Answer:
 *   max(dp[1][0], dp[1][1])
 *
 * Time Complexity:  O(N)
 * Space Complexity: O(N)
 */


 
vector<ll> adj[MAX_N];
ll dp[MAX_N][2];
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;

    for(ll i = 0; i < n - 1; i++){
        ll a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // DP on Tree with DFS: From root go to its children. 
    // Then process children and back-propagate information to parents
    // Two states:
    // dp[u][0]: matching u with none of its children
    // dp[u][1]: matching u with one of its children
    auto dfs = [&](auto&& self, ll u, ll parent) -> void{
        dp[u][0] = 0;
        dp[u][1] = -INF; // at leaf depth, leaf does not have any children to match

        for(auto v : adj[u]){
            if(v == parent) continue;

            // dfs to children
            self(self, v, u);

            // Transition for 1st state:
            dp[u][0] += max(dp[v][0], dp[v][1]);
        }

        // Transition for 2nd state:
        for(auto v : adj[u]){
            if(v == parent) continue;
            // When choosing to match u with v:
            // dp[u][1] = 1 + dp[v][0] (v must not be matched with any of its children previously) + sum(max(dp[t][0], dp[t][1]))
            // sum(max...) represents the contribution of other children such that t != v
            // dp[u][0] = sum(max...) including v -> sum(max..) without v = dp[u][0] - max(dp[v][0], dp[v][1])
            // dp[u][0] has been fully gained all of its necessary information previously
            dp[u][1] = max(dp[u][1], 1 + dp[v][0] + dp[u][0] - max(dp[v][0], dp[v][1]));
        }
    };
    
    dfs(dfs, 1, 0);
    cout << max(dp[1][0], dp[1][1]);
}

