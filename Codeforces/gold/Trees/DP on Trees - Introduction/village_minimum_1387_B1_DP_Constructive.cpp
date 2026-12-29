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
/*
 * Problem: B1 - Village (Minimum)
 * Contest: Baltic Olympiad in Informatics 2020 - Day 2
 * Rating: 2100
 * Link: https://codeforces.com/contest/1387/problem/B1
 *
 * Topics:
 *   - Dynamic Programming on Trees
 *   - Maximum Tree Matching
 *   - Minimum Edge Cover
 *   - Gallai's Identity
 *   - Edge Contribution Counting
 *   - Problem Transformation
 *   - Contribution Replacement
 *   - Bottom-Up DP
 *   - Top-Down DP Reconstruction
 *   - Constructive Algorithm
 *   - Permutation Cycle Insertion
 *   - Recursive Lambda
 *
 * Key Observations:
 *   - Removing an edge divides the tree into two components.
 *     If x villagers move from one component to the other,
 *     exactly x villagers must move in the opposite direction.
 *
 *   - Therefore, every used edge contributes at least 2
 *     to the total distance.
 *
 *   - Since every villager must relocate, the set of used
 *     edges must cover every vertex of the tree.
 *
 *   - By Gallai's Identity:
 *
 *       Minimum Edge Cover + Maximum Matching = N
 *
 *   - Let M be the maximum matching size.
 *     The lower bound on the total distance is:
 *
 *       ans >= 2 * (N - M)
 *
 * Approach:
 *
 *   Step 1: Bottom-Up DP
 *
 *     Root the tree at node 1 and define:
 *
 *     dp[u][0]: Maximum matching in subtree u when
 *               u is matched with none of its children.
 *
 *     dp[u][1]: Maximum matching in subtree u when
 *               u is matched with exactly one child.
 *
 *     Base Cases:
 *       dp[u][0] = 0
 *       dp[u][1] = -INF
 *
 *     Transitions:
 *       dp[u][0] = sum(max(dp[v][0], dp[v][1]))
 *
 *       dp[u][1] = max(
 *           dp[u][0] + 1 + dp[v][0]
 *           - max(dp[v][0], dp[v][1])
 *       )
 *
 *     Store best_child[u] to record the optimal child
 *     selected when using state dp[u][1].
 *
 *     Maximum matching size:
 *       M = max(dp[1][0], dp[1][1])
 *
 *   Step 2: Top-Down DP Reconstruction
 *
 *     Carry a boolean state indicating whether the
 *     current vertex is already matched with its parent.
 *
 *     - If matched with its parent, enforce dp[u][0].
 *     - Otherwise, choose the optimal valid DP state.
 *
 *     When selecting an edge (u, v), construct a
 *     two-vertex permutation cycle:
 *
 *       p[u] = v
 *       p[v] = u
 *
 *   Step 3: Constructive Algorithm
 *
 *     Every unmatched vertex u satisfies p[u] == u.
 *
 *     Since the matching is maximum, no two unmatched
 *     vertices can be adjacent.
 *
 *     Choose any neighbor v and insert u into its
 *     existing permutation cycle:
 *
 *       p[u] = p[v]
 *       p[v] = u
 *
 *     Each matched edge contributes a cost of 2.
 *     Each unmatched vertex increases the cost by 2.
 *
 *     Total Cost:
 *       2 * M + 2 * (N - 2 * M)
 *       = 2 * (N - M)
 *
 *     This achieves the theoretical lower bound,
 *     proving that the construction is optimal.
 *
 * Answer:
 *   Minimum cost: 2 * (N - M)
 *   Optimal permutation: p[1], p[2], ..., p[N]
 *
 * Time Complexity:  O(N)
 * Space Complexity: O(N)
 */

 

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<vector<ll>> adj(n + 1);
    for(ll i = 0; i < n - 1; i++){
        ll a, b; cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // Observation: For an edge (u, v) -> cost = 2 (u -> v and v -> u)
    // For two edges (u, v) and (v, t) -> cost = 4 (u -> v, v -> t, t -> u)
    // -> For a connected component (CC) containing s vertices in a tree:
    // -> cost = 2 * (s - 1)
    // -> decompose the tree into as many CCs as possible to minimize cost such that a CC has at least >= 2 vertices

    // Observation: Supposing that we decompose the tree into m CCs: s1, s2,..., s_m
    // cost = sum 2 * (s_i - 1) = 2 * (N - m) -> maximize m to get min cost
    // A CC here must have at least 2 nodes -> able to choose an edge in each group such that 
    // the chosen edges must not share same endpoints (CCs exist independently of each other)
    // -> Maximum Tree Matching -> ans = 2 * (N - M) on the condition that M is the maximum matching

    // Proving optimization: Supposing there is an edge e connected to CCs: A and B in a tree
    // If x people from A goes to B and conversely -> this edge contributes to cost = 2 * x
    // Gallai's Identity: Minimum Edge Cover + Maximum Edge Matching = N (N is the number of vertices)
    // As all people have to move their houses -> we need minimum number of edges to cover all these people (vertices)
    // to minimize the cost -> cost >= 2 * (N - M)

    // Approach DFS + Constructive Algorithm while in DP Transition
    vector<ll> p(n + 1); // for constructive algorithm
    for(ll i = 1; i <= n; i++) p[i] = i;
    vector<vector<ll>> dp(n + 1, vector<ll>(2)); // For Maximum Tree Matching

    // dfs1: bottom-up DP to determine optimal value
    vector<ll> best_child(n + 1, -1);
    auto dfs1 = [&](auto&& self, ll u, ll parent) -> void{
        dp[u][0] = 0; // case 1: taking no edge -> no constraint
        dp[u][1] = -INF; // case 2: taking an edge -> constraint on child v
        for(auto v : adj[u]){
            if(v == parent) continue;

            // Go to child first
            self(self, v, u);

            // Transition - Case 1:
            dp[u][0] += max(dp[v][0], dp[v][1]);
        } 
        // Transition - Case 2:
        for(auto v : adj[u]){
            if(v == parent) continue;

            ll contribution = dp[v][0] + 1 + dp[u][0] - max(dp[v][1], dp[v][0]);
            if(contribution > dp[u][1]){
                dp[u][1] = contribution;
                best_child[u] = v;
            }
        }
    };
    // dfs2: top-down DP for reconstruction
    // *Carry 1 more state "matched" to check whether the child has been matched with its parent
    auto dfs2 = [&](auto&& self, ll u, ll parent, ll matched) -> void{
        ll chosen = -1;
        // Choose state 1 only if u is available and matching with a child is beneficial
        if(!matched && dp[u][1] > dp[u][0]){
            chosen = best_child[u];
            p[u] = chosen;
            p[chosen] = u;
        }

        // Go to children then
        for(auto v : adj[u]){
            if(v == parent) continue;
            self(self, v, u, v == chosen);
        }
    };
    // Get maximum matching
    dfs1(dfs1, 1, 0);
    ll M = max(dp[1][0], dp[1][1]); // Maximum Matching
    
    // Matching nodes
    dfs2(dfs2, 1, 0, false);
    // Process unmatched node
    for(ll u = 1; u <= n; u++){
        if(p[u] == u){
            auto v = adj[u][0];
            p[u] = p[v];
            p[v] = u;
        }
    }

    cout << 2 * (n - M) << "\n";
    for(ll u = 1; u <= n; u++) cout << p[u] << " ";


}

