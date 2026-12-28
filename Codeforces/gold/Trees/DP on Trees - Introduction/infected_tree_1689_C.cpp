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
 * Problem: C - Infected Tree
 * Contest: Codeforces Round 798 (Div. 2)
 * Rating: 1600
 * Link: https://codeforces.com/contest/1689/problem/C
 *
 * Topics:
 *   - Dynamic Programming on Trees
 *   - Binary Tree
 *   - Subtree Size Aggregation
 *   - Depth-First Search (DFS)
 *   - Postorder Traversal
 *   - Bottom-Up DP
 *   - Subtree Decomposition
 *   - Contribution Optimization
 *   - Recursive Lambda
 *
 * Approach:
 *   Root the binary tree at node 1 and maintain:
 *
 *   sz[u]: Size of the subtree rooted at u.
 *
 *   dp[u]: Maximum number of vertices that can be saved
 *          in the subtree of u, assuming u is infected.
 *
 * Initialization:
 *   sz[u] = 1
 *   dp[u] = 0
 *
 * Subtree Size Transition:
 *   sz[u] = 1 + sum(sz[v])
 *   for every child v of u.
 *
 * DP Transitions:
 *
 *   Case 1: u has no children.
 *     dp[u] = 0
 *
 *   Case 2: u has exactly one child v.
 *     dp[u] = sz[v] - 1
 *
 *   Case 3: u has exactly two children a and b.
 *     dp[u] = max(
 *         sz[a] - 1 + dp[b],
 *         sz[b] - 1 + dp[a]
 *     )
 *
 * Key Observations:
 *   - Deleting a child v saves every descendant of v.
 *     Since the deleted vertex itself is not counted,
 *     the immediate contribution is sz[v] - 1.
 *
 *   - When a node has two children, deleting one child
 *     allows the infection to spread to the other.
 *
 *   - Greedily deleting the larger subtree is not
 *     necessarily optimal, because the remaining subtree
 *     may provide a greater future contribution.
 *
 *   - Maximize the sum of immediate gain from deletion
 *     and optimal future gain from the remaining subtree.
 *
 *   - Both subtree sizes and DP states can be computed
 *     simultaneously using a single postorder DFS.
 *
 *   - No additional top-down traversal is required,
 *     since only the optimal value is requested.
 *
 * Answer:
 *   dp[1]
 *
 * Time Complexity:  O(N) per test case
 * Space Complexity: O(N)
 */


 
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll t; cin >> t;
    while(t--){
        ll n; cin >> n;
        vector<vector<ll>> adj(n + 1);
        vector<ll> sz(n + 1, 1), dp(n + 1, 0);

        for(ll i = 0; i < n - 1; i++){
            ll a, b; cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        // Observation: When deleting node u -> the score is the size of subtree
        // rooted at u - 1 = sz[u] - 1

        // Observation: Supposing that dp[u] is maximum number 
        // of nodes that could be saved at subtree rooted u on condition that u is infected
        // case 1: dp[u] = 0 -> Node u does not have child
        // case 2: Node u has only one child v -> dp[u] = sz[v] - 1
        // case 3: Node u has two child v -> dp[u] = max(sz[a] - 1 + dp[b], sz[b] - 1 + dp[a])
        // The first one if we decide to delete a and let the infection goes to b. The second one is reverse

        // Bottom-up DP: DFS from parents to children first and backpropagate the information
        auto dfs = [&](auto&& self, ll u, ll parent) -> void{
            vector<ll> children; // store children of u

            for(auto v : adj[u]){
                if(v == parent) continue;

                // Go to child first
                self(self, v, u);

                // Transition for size
                sz[u] += sz[v];
                children.push_back(v);
            }

            if((ll)children.size() == 1){ // case 2
                auto v = children.back();
                dp[u] = sz[v] - 1;
            }
            else if((ll)children.size() == 2){ // case 3
                auto a = children[0];
                auto b = children[1];

                // Transition
                dp[u] = max(sz[a] - 1 + dp[b], sz[b] - 1 + dp[a]);
            }
        };

        dfs(dfs, 1, 0);
        cout << dp[1] << "\n";
    }

    
}

