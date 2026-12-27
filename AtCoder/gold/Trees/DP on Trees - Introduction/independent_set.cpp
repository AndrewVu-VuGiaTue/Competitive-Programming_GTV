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
 * Problem: P - Independent Set
 * Contest: AtCoder Educational DP Contest
 * Link: https://atcoder.jp/contests/dp/tasks/dp_p
 *
 * Topics:
 *   - Dynamic Programming on Trees
 *   - Counting DP
 *   - Independent Set
 *   - Depth-First Search (DFS)
 *   - Postorder Traversal
 *   - Subtree Decomposition
 *   - Addition Principle
 *   - Multiplication Principle
 *   - Modular Arithmetic
 *   - Recursive Lambda
 *
 * Approach:
 *   Root the tree at node 1 and define two DP states:
 *
 *   dp[u][0]: Number of valid colorings in the subtree
 *             of u when u is painted white.
 *
 *   dp[u][1]: Number of valid colorings in the subtree
 *             of u when u is painted black.
 *
 *   Base Cases:
 *     dp[u][0] = 1
 *     dp[u][1] = 1
 *
 *   Transitions:
 *     dp[u][0] = product(dp[v][0] + dp[v][1])
 *     dp[u][1] = product(dp[v][0])
 *
 *     where v is a child of u.
 *
 * Key Observations:
 *   - If u is white, each child can be either white
 *     or black.
 *
 *   - If u is black, all of its children must be white,
 *     since adjacent black vertices are forbidden.
 *
 *   - Child subtrees are independent once the color
 *     of their parent is fixed.
 *
 *   - Use the Addition Principle to combine mutually
 *     exclusive color choices within a subtree.
 *
 *   - Use the Multiplication Principle to combine
 *     independent colorings across different subtrees.
 *
 *   - Initialize both DP states to 1, the multiplicative
 *     identity, which also handles leaf nodes naturally.
 *
 *   - Process children before their parent using
 *     postorder DFS.
 *
 * Answer:
 *   (dp[1][0] + dp[1][1]) % MOD
 *
 * Time Complexity:  O(N)
 * Space Complexity: O(N)
 */



vector<vector<ll>> adj(MAX_N);
vector<vector<ll>> dp(MAX_N, vector<ll>(2, 1));
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    for(ll i = 0; i < n - 1; i++){
        ll a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Observation: For a parent node u, there are two states:
    // -case 1: u is not painted -> dp[u][0] = product of(dp[v][0] + dp[v][1])
    // v is u child
    // -case 2: u is painted -> dp[u][1] = product of(dp[v][0]) such that v is u child
    // *u children now is not allowed to be painted in black
    // Base case: dp[u][0] = dp[u][1] = 1. There is one way to paint each color for a vertex
    
    // DFS to start from root, go to children, and backpropagate information to parents
    auto dfs = [&](auto&& self, ll u, ll parent) -> void{
        for(auto v : adj[u]){
            if(v == parent) continue;
            
            // Go to children first
            self(self, v, u);

            // Update answer
            dp[u][0] = (dp[v][0] + dp[v][1]) % MOD * dp[u][0] % MOD; // case 1
            dp[u][1] = dp[u][1] * dp[v][0] % MOD; // case 2
        }
    };
    dfs(dfs, 1, 0);
    cout << (dp[1][0] + dp[1][1]) % MOD;
}

