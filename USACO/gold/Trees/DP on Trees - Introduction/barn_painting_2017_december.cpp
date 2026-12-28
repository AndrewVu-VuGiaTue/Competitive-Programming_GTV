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
 * Problem: Barn Painting
 * Contest: USACO 2017 December - Gold
 * Problem 2
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=766
 *
 * Topics:
 *   - Dynamic Programming on Trees
 *   - Counting DP
 *   - Tree Coloring
 *   - State Masking
 *   - Constraint-Based Initialization
 *   - Depth-First Search (DFS)
 *   - Postorder Traversal
 *   - Subtree Decomposition
 *   - Addition Principle
 *   - Multiplication Principle
 *   - Modular Arithmetic
 *   - Recursive Lambda
 *
 * Approach:
 *   Root the tree at node 1 and define three DP states:
 *
 *   dp[u][c]: Number of valid colorings in the subtree
 *             of u when u is painted with color c.
 *
 *   Initialization:
 *     For an uncolored node u:
 *       dp[u][0] = dp[u][1] = dp[u][2] = 1
 *
 *     For a node u with a predetermined color c:
 *       dp[u][c] = 1
 *       dp[u][j] = 0 for every j != c
 *
 *   Transitions:
 *     dp[u][0] *= dp[v][1] + dp[v][2]
 *     dp[u][1] *= dp[v][0] + dp[v][2]
 *     dp[u][2] *= dp[v][0] + dp[v][1]
 *
 *     for every child v of u, modulo MOD.
 *
 * Key Observations:
 *   - Adjacent vertices must have different colors.
 *
 *   - Once the color of a parent is fixed, its child
 *     subtrees become independent subproblems.
 *
 *   - Use the Addition Principle to combine valid
 *     color choices within each child subtree.
 *
 *   - Use the Multiplication Principle to combine
 *     independent colorings across child subtrees.
 *
 *   - Enforce predetermined colors through state masking
 *     during initialization.
 *
 *   - Invalid states are initialized to zero and remain
 *     zero throughout multiplicative transitions.
 *     Therefore, no additional constraint checks or
 *     color mapping arrays are required during DFS.
 *
 *   - Process children before their parent using
 *     postorder DFS.
 *
 * Answer:
 *   (dp[1][0] + dp[1][1] + dp[1][2]) % MOD
 *
 * Time Complexity:  O(N + K) = O(N)
 * Space Complexity: O(N)
 */

 

vector<vector<ll>> adj(MAX_N);
vector<vector<ll>> dp(MAX_N, vector<ll>(3, 1));
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("barnpainting.in", "r", stdin);
    freopen("barnpainting.out", "w", stdout);
    ll n, k; cin >> n >> k;
    for(ll i = 0; i < n - 1; i++){
        ll a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Observation: For a node u, if it is colored -> its contribution is fixed with that color
    // Base case: dp[u][c] = 1 with designated color, dp[u][c_other] = 0 for others
    // For node with no constraint (un-colored) -> dp[u][c] = 1 such that c is any valid color
    for(ll i = 0; i < k; i++){
        ll b, c; cin >> b >> c;
        c--;
        for(ll j = 0; j < 3; j++){
            if(j != c) dp[b][j] = 0;
        }
    }

    // Recurrence: dp[u][c] = product(dp[v][c_other_1] + dp[v][c_other_2]) * dp[u][c]
    // for every child v of u
    // DFS from parent to children and backpropagate information
    auto dfs = [&](auto&& self, ll u, ll parent) -> void{
        for(auto v : adj[u]){
            if(parent == v) continue;

            // Go to child first
            self(self, v, u);

            // Transition
            dp[u][0] = dp[u][0] * ((dp[v][1] + dp[v][2]) % MOD) % MOD;
            dp[u][1] = dp[u][1] * ((dp[v][2] + dp[v][0]) % MOD) % MOD;
            dp[u][2] = dp[u][2] * ((dp[v][0] + dp[v][1]) % MOD) % MOD;
        }
    };
    dfs(dfs, 1, 0);
    cout << ((dp[1][0] + dp[1][1]) % MOD + dp[1][2]) % MOD;
}

