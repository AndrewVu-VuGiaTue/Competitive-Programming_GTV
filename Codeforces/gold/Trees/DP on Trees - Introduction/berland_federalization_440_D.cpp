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
 * Problem: D - Berland Federalization
 * Contest: Codeforces Testing Round 10
 * Rating: 2200
 * Link: https://codeforces.com/problemset/problem/440/D
 *
 * Topics:
 *   - Dynamic Programming on Trees
 *   - Tree Knapsack DP
 *   - Connected Components
 *   - Edge Removal Optimization
 *   - Incremental Subtree Merging
 *   - Rolling DP
 *   - Subtree Size Optimization
 *   - Bottom-Up DP
 *   - Top-Down DP Reconstruction
 *   - DP History Tracking
 *   - Reverse Merging Order
 *   - State Rollback
 *   - Recursive Lambda
 *
 * Key Observations:
 *   - Only one connected component is required to
 *     contain exactly K vertices.
 *
 *   - Every connected component in a rooted tree
 *     has a unique highest vertex.
 *
 *   - Therefore, root the tree at node 1 and consider
 *     every vertex u as the highest vertex of the
 *     desired connected component.
 *
 *   - Carry the component size as an additional DP
 *     dimension to enforce the exact-size constraint.
 *
 * Approach:
 *
 *   Step 1: Bottom-Up Tree Knapsack DP
 *
 *     Define:
 *
 *       dp[u][s]: Minimum number of internal edge cuts
 *                 required to obtain a connected component
 *                 containing exactly s vertices,
 *                 lying within subtree u and containing u.
 *
 *     The cost of removing the parent edge of u
 *     is not included in this state.
 *
 *     Base Cases:
 *
 *       dp[u][1] = 0
 *       dp[u][s] = INF for all other sizes
 *
 *     Process child subtrees incrementally using
 *     postorder DFS and a temporary DP array.
 *
 *     Suppose v is a child of u:
 *
 *       i: Current component size before merging v.
 *       j: Number of vertices selected from subtree v.
 *
 *     Case 1: Exclude the entire subtree v.
 *
 *       Remove edge (u, v), keeping the current size.
 *
 *       ndp[i] = min(ndp[i], dp[u][i] + 1)
 *
 *     Case 2: Include j vertices from subtree v.
 *
 *       Retain edge (u, v) and merge a connected
 *       component containing v into the current component.
 *
 *       ndp[i + j] = min(
 *           ndp[i + j],
 *           dp[u][i] + dp[v][j]
 *       )
 *
 *     Constraint:
 *
 *       1 <= j <= min(sz[v], K - i)
 *
 *     Use a temporary DP array to prevent merging
 *     the same child subtree multiple times.
 *
 *     After processing child v:
 *
 *       dp[u] = move(ndp)
 *       sz[u] += sz[v]
 *
 *   Step 2: Store DP History
 *
 *     Define:
 *
 *       choice[e][s] = j
 *
 *     When merging a child through edge e, reaching
 *     component size s with optimal cost requires
 *     selecting j vertices from that child subtree.
 *
 *       j = 0: Remove the corresponding edge.
 *       j > 0: Retain the edge and select j vertices.
 *
 *     Record the chosen value whenever a transition
 *     improves the minimum cost.
 *
 *     Each edge corresponds to exactly one merging
 *     stage, allowing reconstruction information
 *     to be indexed by edge ID and component size.
 *
 *   Step 3: Find the Optimal Component Root
 *
 *     The optimal component does not necessarily
 *     contain the original root, node 1.
 *
 *     If the highest vertex of the component is u:
 *
 *       u == 1: No additional parent edge removal.
 *       u != 1: Remove its parent edge with cost 1.
 *
 *     Therefore:
 *
 *       ans = min(dp[u][K] + (u != 1))
 *       for every vertex u.
 *
 *     Store best_root as the vertex achieving
 *     the minimum total cost.
 *
 *   Step 4: Top-Down DP Reconstruction
 *
 *     Start reconstruction from (best_root, K).
 *
 *     Process children in reverse merging order
 *     to recover the previous DP states.
 *
 *     For a child v connected through edge e:
 *
 *       j = choice[e][s]
 *
 *     If j == 0:
 *
 *       - Exclude the entire child subtree.
 *       - Add edge e to the removed-edge list.
 *
 *     Otherwise:
 *
 *       - Retain edge e.
 *       - Recursively reconstruct state (v, j).
 *
 *     After reconstructing the child, roll back
 *     the current component size:
 *
 *       s -= j
 *
 *     This reverses the forward merging transition:
 *
 *       previous_size + j = current_size
 *
 *     After processing all children, s must return
 *     to 1, corresponding to the initial base case.
 *
 *     Finally, if best_root != 1, remove its parent
 *     edge to isolate the selected component.
 *
 * Complexity Optimization:
 *
 *   - A naive Tree Knapsack implementation requires
 *     O(NK^2) time.
 *
 *   - Restrict the merging loops using actual subtree
 *     sizes and the remaining capacity K - i.
 *
 *   - The total number of size-pair transitions
 *     across all merges is bounded by O(N^2).
 *
 *   - Rolling DP avoids storing a separate full
 *     DP table for every intermediate merging stage.
 *
 *   - Reconstruction history requires O(NK) space.
 *
 * Invariants:
 *
 *   removed.size() == ans
 *
 *   Every reconstructed DP state returns to size 1
 *   after reversing all its child merges.
 *
 * Answer:
 *   Minimum cuts: ans
 *   Followed by the original indices of removed edges.
 *
 * Time Complexity:  O(N^2)
 * Space Complexity: O(NK)
 */



int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;
    vector<vector<pll>> adj(n + 1);
    for(ll i = 0; i < n - 1; i++){
        ll a, b; cin >> a >> b;
        adj[a].push_back({b, i + 1}); // store index for reconstruction
        adj[b].push_back({a, i + 1});
    }

    // Observation: The problem requires a Connected Component (CC ~ states) of size k
    // -> find a CC such that the number of edges connecting it with the outside is minimum
    // Define: dp[u][s] is the minimum cuts to create that component such that:
    // -the component wholly lying within the subtree rooted at u
    // -the component contains exactly s nodes, including u
    // -have not accounted for the cost of an edge between u and its parent (a cut)
    // Base case: dp[u][1] = 0

    // Observation: DP Recurrence + Knapsack DP on Tree
    // Supposing that v is a child from u:
    // -case 1: does not take the subtree rooted at v
    // -> +1 contribution to the cut as now the component has a road to the outside (subtree rooted at v)
    // -> dp[u][i] = dp[u][i] + 1 (still retaining j nodes in the component)
    // -case 2: take the subtree rooted at v with a component of size j
    // -> dp[u][i + j] = dp[u][i] + dp[v][j]

    vector<vector<ll>> dp(n + 1, vector<ll>(k + 1, INF)); // INF means unreachable state yet
    vector<ll> sz(n + 1, 1); // use sz to add more limits for loops when transitioning

    // For reconstruction
    // *** Define choice[e][s] = j as when merging a child through an edge having index e
    // to reach component size of s  with optimal cost, we take j node from child's subtree
    // parent_edge to denote the edge index containing u and its parent

    // dfs1: bottom-up dp + rollng dp
    vector<vector<ll>> choice(n, vector<ll>(k + 1, -1));
    vector<ll> parent_edge(n + 1, -1);
    auto dfs1 = [&](auto&& self, ll u, ll parent) -> void{
        dp[u][1] = 0; // Base case
        for(auto [v, id] : adj[u]){
            if(v == parent) continue;

            // Label parent edge
            parent_edge[v] = id;

            // Go to child first
            self(self, v, u);

            // *** use a rolling dp array whenever trying to merge a child
            // -> prevent double counting a subtree
            vector<ll> ndp(k + 1, INF);
            // at the moment of processing v, sz[u] means number of nodes belonging to already processed subtrees
            for(ll i = 1; i <= min(sz[u], k); i++){
                if(dp[u][i] == INF) continue; // unreachable yet

                // case 1: does not take child's subtree
                if(dp[u][i] + 1 < ndp[i]){
                    ndp[i] = dp[u][i] + 1;
                    choice[id][i] = 0;
                }

                // case 2: take child's subtree
                for(ll j = 1; j <= min(sz[v], k - i); j++){
                    if(dp[v][j] == INF) continue;

                    if(dp[u][i] + dp[v][j] < ndp[i + j]){
                        ndp[i + j] = dp[u][i] + dp[v][j];
                        choice[id][i + j] = j;
                    }
                }
            }
            // Transition after considering subtree rooted at v
            dp[u] = move(ndp);
            sz[u] += sz[v]; 
        }
    };

    dfs1(dfs1, 1, 0);
    // *** dp[1][k] is not always the optimal answer as the optimized component can lie within 
    // deeply in the tree, not containing the root 1
    // Observation: Supposing that the component lying within the subtree rooted at u
    // -> if u == 1 (root): no need to cut one more edge between u and its parent
    // -> otherwise, u != 1: +1 contribution to remove that edge
    ll ans = INF;
    ll best_root = -1;
    for(ll u = 1; u <= n; u++){
        ll cost = dp[u][k] + (u != 1);
        if(cost < ans){
            ans = cost;
            best_root = u;
        }
    }

    // dfs2: top-down dp for reconstruction
    vector<ll> removed;
    // Observation: For reconstruction, we must go from backward
    // For example, in dfs1 (forward dp): merge child 2 -> merge child 3
    // in dfs2: child 3 -> child 2
    auto dfs2 = [&](auto&& self, ll u, ll s) -> void{
        for(ll i = (ll)adj[u].size() - 1; i >= 0; i--){
            auto [v, id] = adj[u][i];

            if(id == parent_edge[u]) continue;

            // Number of nodes taken from child v
            ll j = choice[id][s];

            if(j == 0) removed.push_back(id); // not taking subtree v (taking no nodes)
            else self(self, v, j);  // reconstruct the selected component in v

            // Roll back to the previous DP state
            s -= j;
        }
    };
    dfs2(dfs2, best_root, k);

    // +1 contribution from u and its parent
    if(best_root != 1) removed.push_back(parent_edge[best_root]);
    cout << ans << "\n";
    for(auto id : removed) cout << id << "\n";
}

