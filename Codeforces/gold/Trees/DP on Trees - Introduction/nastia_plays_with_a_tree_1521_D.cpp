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
 * Problem: D - Nastia Plays with a Tree
 * Contest: Codeforces Round 720 (Div. 2)
 * Rating: 2500
 * Link: https://codeforces.com/contest/1521/problem/D
 *
 * Topics:
 *   - Dynamic Programming on Trees
 *   - Degree-Constrained Tree DP
 *   - Tree b-Matching (b = 2)
 *   - Problem Decomposition
 *   - Contribution Replacement
 *   - Top-2 Gain Optimization
 *   - Bottom-Up DP
 *   - Top-Down DP Reconstruction
 *   - Constraint Propagation
 *   - Connected Components
 *   - Path Traversal
 *   - Endpoint Detection
 *   - Constructive Algorithm
 *   - Recursive Lambda
 *
 * Key Observations:
 *   - A bamboo is a connected tree in which every
 *     vertex has degree at most 2.
 *
 *   - Decompose the problem into two independent phases:
 *
 *       Phase 1: Remove the minimum number of edges
 *                such that every remaining component
 *                is a path or an isolated vertex.
 *
 *       Phase 2: Connect these components through
 *                their endpoints to form a bamboo.
 *
 *   - Removing K edges from a tree produces K + 1
 *     connected components.
 *
 *   - Exactly K new edges are sufficient to connect
 *     these components into a single path.
 *
 *   - Therefore:
 *
 *       Minimum Operations = Minimum Removed Edges
 *
 * Approach:
 *
 *   Step 1: Bottom-Up Degree-Constrained Tree DP
 *
 *     Root the tree at node 1 and define:
 *
 *     dp[u][0]: Minimum removed edges inside subtree u,
 *               assuming its parent edge is removed.
 *               u can retain at most two child edges.
 *
 *     dp[u][1]: Minimum removed edges inside subtree u,
 *               assuming its parent edge is retained.
 *               u can retain at most one child edge.
 *
 *     The cost of removing the parent edge itself
 *     is handled by the parent's transition.
 *
 *     Base Cases:
 *       dp[u][0] = dp[u][1] = 0
 *
 *     Baseline:
 *       Assume all child edges of u are removed.
 *
 *       cost[u] = sum(1 + dp[v][0])
 *       for every child v of u.
 *
 *     Contribution Replacement:
 *
 *       Cost of removing (u, v) = 1 + dp[v][0]
 *       Cost of retaining (u, v) = dp[v][1]
 *
 *       gain[v] = 1 + dp[v][0] - dp[v][1]
 *
 *     A larger gain represents a greater reduction
 *     in the number of removed edges.
 *
 *     Maintain the two largest positive gains g1, g2
 *     and their corresponding children.
 *
 *     Initialize both gains to zero to handle cases
 *     with fewer than two beneficial child edges.
 *
 *     Transitions:
 *
 *       dp[u][0] = cost[u] - g1 - g2
 *       dp[u][1] = cost[u] - g1
 *
 *     Store best_child_1[u] and best_child_2[u]
 *     for reconstruction.
 *
 *     Since the root has no parent:
 *
 *       Minimum Operations = dp[1][0]
 *
 *   Step 2: Top-Down DP Reconstruction
 *
 *     Carry a boolean state "retained" indicating
 *     whether the current vertex retains its parent edge.
 *
 *     - If retained is false:
 *         Retain up to two best child edges.
 *
 *     - If retained is true:
 *         Retain only the best child edge.
 *
 *     For every child v:
 *
 *       keep = (v == chosen_child_1 ||
 *               v == chosen_child_2)
 *
 *     - If keep is true:
 *         Insert edge (u, v) into the new adjacency list.
 *
 *     - Otherwise:
 *         Store edge (u, v) in the removed-edge list.
 *
 *     Propagate keep as the retained state of child v.
 *
 *     The resulting forest contains only paths
 *     and isolated vertices.
 *
 *   Step 3: Endpoint Detection
 *
 *     Every path component has exactly two endpoints
 *     whose degrees are equal to 1.
 *
 *     An isolated vertex has degree 0 and acts as
 *     both endpoints of its component.
 *
 *     Iterate over unvisited vertices whose degrees
 *     in the reconstructed forest are at most 1.
 *
 *     Walk along each path while maintaining the
 *     previous and current vertices.
 *
 *     Continue until no unvisited direction remains,
 *     then store the pair of endpoints:
 *
 *       endpoints[i] = {start, end}
 *
 *     Each component is traversed exactly once.
 *
 *   Step 4: Constructive Component Merging
 *
 *     Connect consecutive path components by adding
 *     an edge between the ending endpoint of the
 *     current component and the starting endpoint
 *     of the next component.
 *
 *       added[i] = {
 *           endpoints[i].second,
 *           endpoints[i + 1].first
 *       }
 *
 *     This preserves the degree constraint and
 *     introduces no cycles in the final graph.
 *
 *     For K removed edges, there are K + 1 components
 *     and exactly K newly added edges.
 *
 *   Step 5: Construct Operations
 *
 *     Pair each removed edge with an added edge:
 *
 *       remove (x1, y1)
 *       add    (x2, y2)
 *
 *     Intermediate graphs are allowed to be disconnected.
 *
 * Optimality:
 *   - Every valid final bamboo must retain a subset
 *     of original edges with maximum degree at most 2.
 *
 *   - Tree DP minimizes the number of original edges
 *     that must be removed under this constraint.
 *
 *   - The constructive phase connects the resulting
 *     components using exactly the same number of edges.
 *
 *   - Thus, the construction achieves the minimum
 *     possible number of operations.
 *
 * Invariants:
 *   removed.size() == dp[1][0]
 *   endpoints.size() == removed.size() + 1
 *   added.size() == removed.size()
 *   next_adj[u].size() <= 2 for every vertex u
 *
 * Answer:
 *   Minimum operations: dp[1][0]
 *   Followed by all edge replacement operations.
 *
 * Time Complexity:  O(N) per test case
 * Space Complexity: O(N)
 */



// struct to contain information about an operation
struct Operation{
    ll x1, y1; // remove edge
    ll x2, y2; // added edge
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll t; cin >> t;
    while(t--){
        ll n; cin >> n;
        vector<vector<ll>> adj(n + 1);
        for(ll i = 0; i < n - 1; i++){
            ll a, b; cin >> a >> b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }

        // Observation: Problem decomposition:
        // -phase 1: delete edges until a component is a path or a single vertex
        // -phase 2: connect those components through endpoints to form a valid one
        // -> delete k edges -> k + 1 components, connecting them together through k new edges
        // -> min operations = min edges removed

        // Observation: b-Matching on Tree Problems. Define
        // -case 1: dp[u][0] as the min number of removed edges from the subtree rooted at u
        // on the condition that the edge between u and its parent is removed -> u can carry maximum of 2 children
        // -case 2: dp[u][1] still the same as dp[u][0] with a new condition that the edge between
        // u and its parent is retained -> u can carry maximum of 1 children
        // Base case: dp[u][0] = dp[u][1] = 0 at leaf nodes

        // Observation: Transition + Recurrence
        // Provided that cutting all the edges from u and its children
        // cost[u] = sum(1 + dp[v][0]) such that v is every child of u
        // When keeping an edge (u, v): new_contribution = new_cost - old_cost = dp[v][1] - (1 + dp[v][0])
        // new_contribution min -> cost min -> operation min
        // Define gain[v] = 1 + dp[v][0] - dp[v][1] -> gain max -> operation min
        // Recurrence: 
        // dp[u][0] = cost[u] - g1 - g2 (u can keep 2 children) such that g1, g2 is the maximum gain 
        // *** in case there is not enough children -> use identity element 0
        // dp[u][1] = cost[u] - g1
        // -> ans = dp[1][0] as root does not have parent
        
        // Bottom-up DP: Calculate min operations
        vector<ll> best_child_1(n + 1, -1), best_child_2(n + 1, -1); // These are for rescontruction later
        vector<vector<ll>> dp(n + 1, vector<ll>(2, 0));
        auto dfs1 = [&](auto&& self, ll u, ll parent) -> void{
            ll g1, g2; g1 = g2 = 0;
            ll cost = 0;
            for(auto v : adj[u]){
                if(v == parent) continue;

                // Go to child first
                self(self, v, u);

                // Update g1, g2, cost[u]
                cost += (1 + dp[v][0]);

                if(1 + dp[v][0] - dp[v][1] > g1){
                    g2 = g1;
                    g1 = 1 + dp[v][0] - dp[v][1];
                    best_child_2[u] = best_child_1[u]; // update best children
                    best_child_1[u] = v;
                }
                else if(1 + dp[v][0] - dp[v][1] > g2){
                    g2 = 1 + dp[v][0] - dp[v][1];
                    best_child_2[u] = v;
                }
            }
            // Transition
            dp[u][0] = cost - g1 - g2;
            dp[u][1] = cost - g1;
        };

        // Top-down DP: Reconstruction
        // Add another state "retained" to check if u is still keeping an edge with its parent
        vector<pll> removed; // store removed edge
        vector<vector<ll>> next_adj(n + 1); // store components after cutting an edge
        auto dfs2 = [&](auto&&self, ll u, ll parent, bool retained) -> void{
            ll child_1 = best_child_1[u];
            ll child_2 = -1;

            // Parent edge is removed -> u can retain 2 children
            if(!retained) child_2 = best_child_2[u];

            for(auto v : adj[u]){
                if(v == parent) continue;

                bool keep = (v == child_1 || v == child_2);

                if(keep){ // retain the edge (u, v)
                    next_adj[u].push_back(v);
                    next_adj[v].push_back(u);
                }
                else removed.push_back({u, v}); // does not retain the edge (u, v)
                
                // Go to child then
                self(self, v, u, keep);
            }
        };

        dfs1(dfs1, 1, 0);
        dfs2(dfs2, 1, 0, false);

        // Process merging and finding endpoints to merge
        // An endpoints always have degree = 1 (a path) or degree = 0 (single node)
        // -> next_adj[u].size() <= 1
        vector<bool> visited(n + 1, false); 
        vector<pll> endpoints;
        for(auto u = 1; u <= n; u++){
            if(visited[u]) continue; // already processed

            if(next_adj[u].size() >= 2) continue; // not an endpoint

            ll start = u;
            ll cur = u;
            ll prev = -1;
            while(true){
                visited[cur] = true;
                ll nxt = -1;
                // Go through the path
                for(auto v : next_adj[cur]){
                    if(v == prev) continue; // only go to the another endpoint
                    nxt = v;
                    break;
                }

                if(nxt == -1) break; // has reached an endpoint
                prev = cur;
                cur = nxt;
            }
            endpoints.push_back({start, cur}); // add enpoints
        }
        
        // Merge last endpoint of a component to first endpoint of a component
        // No need to concern for a repeated edge for single node case such as {3, 3} and {4, 4}
        // -> They can be merged into each other and carry 1 more degree -> not violating degree constraint
        // For two endpoints case -> u, v are unique and each carry 1 degree -> valid
        vector<pll> added;
        for(ll i = 0; i + 1 < (ll)endpoints.size(); i++){
            added.push_back({endpoints[i].second, endpoints[i + 1].first});
        }

        // Query answer
        cout << dp[1][0] << "\n";
        vector<Operation> ops;
        for(ll i = 0; i < (ll)removed.size(); i++){
            ops.push_back({removed[i].first, removed[i].second, added[i].first, added[i].second});
        }
        for(auto &[x1, y1, x2, y2] : ops) cout << x1 << " " << y1 << " " << " " << x2 << " " << y2 << "\n";
    }
}

