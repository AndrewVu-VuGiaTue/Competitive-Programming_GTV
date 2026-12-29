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
 *   - Greedy Algorithms
 *   - Maximum Tree Matching
 *   - Minimum Edge Cover
 *   - Gallai's Identity
 *   - Exchange Argument
 *   - Edge Contribution Counting
 *   - Problem Transformation
 *   - Depth-First Search (DFS)
 *   - Postorder Traversal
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
 *     The theoretical lower bound is:
 *
 *       ans >= 2 * (N - M)
 *
 * Approach:
 *
 *   Step 1: Initialize Identity Permutation
 *
 *     p[u] = u for every vertex u.
 *     A vertex is unmatched if p[u] == u.
 *
 *   Step 2: Greedy Maximum Tree Matching
 *
 *     Root the tree at node 1 and perform postorder DFS.
 *     Process all descendants of a child v before
 *     attempting to match v with its parent u.
 *
 *     If both u and v are unmatched:
 *
 *       p[u] = v
 *       p[v] = u
 *       M++
 *
 *     This constructs a two-vertex permutation cycle
 *     while simultaneously computing the matching size.
 *
 * Greedy Correctness (Exchange Argument):
 *
 *   - Prioritize matching a leaf of the remaining
 *     tree with its parent.
 *
 *   - If a maximum matching already contains this edge,
 *     the greedy decision is optimal.
 *
 *   - Otherwise, the parent must be matched with another
 *     vertex; if both were unmatched, we could increase
 *     the matching size.
 *
 *   - Replace the parent's existing matched edge with
 *     the edge connecting the parent and the leaf.
 *
 *   - The matching size remains unchanged.
 *     Hence, there always exists a maximum matching
 *     containing the greedy choice.
 *
 *   - Repeating this process through postorder DFS
 *     produces a maximum matching in O(N) time.
 *
 *   Step 3: Constructive Algorithm
 *
 *     After maximum matching, every unmatched vertex u
 *     still satisfies p[u] == u.
 *
 *     Since no two unmatched vertices can be adjacent,
 *     choose any neighbor v and insert u into its
 *     existing permutation cycle:
 *
 *       p[u] = p[v]
 *       p[v] = u
 *
 *     This eliminates the fixed point while preserving
 *     the validity of the permutation.
 *
 * Optimality:
 *
 *   - Each matched edge contributes a cost of 2.
 *   - There are N - 2 * M unmatched vertices.
 *   - Inserting each unmatched vertex increases cost by 2.
 *
 *     Total Cost:
 *
 *       2 * M + 2 * (N - 2 * M)
 *       = 2 * (N - M)
 *
 *   - The construction achieves the theoretical lower
 *     bound and is therefore optimal.
 *
 * Advantages over the Tree DP Approach:
 *   - No DP states required.
 *   - No best_child array required.
 *   - No separate reconstruction DFS.
 *   - Compute and construct maximum matching simultaneously.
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

    // Approach DFS + Constructive Algorithm with Greedy
    vector<ll> p(n + 1); // for constructive algorithm
    for(ll i = 1; i <= n; i++) p[i] = i;
    ll M = 0;
    
    // Greedy Reconstruction: prioritize matching leaf u with its parent
    auto dfs2 = [&](auto&& self, ll u, ll parent) -> void{
        for(auto v : adj[u]){
            if(v == parent) continue;

            // Go to child first
            self(self, v, u);
            if(p[u] == u && p[v] == v){
                p[u] = v; 
                p[v] = u;
                M++;
            }
        }
    };
    // Reconstrucion + Get Maximum Matching
    dfs2(dfs2, 1, 0);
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

