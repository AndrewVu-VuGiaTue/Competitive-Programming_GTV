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
 * Problem: Superbull
 * Contest: USACO 2015 February - Silver
 * Problem ID: 531
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=531
 *
 * Topics:
 *   - Graph Theory
 *   - Graph Modeling
 *   - Maximum Spanning Tree (MaxST)
 *   - Dense Prim's Algorithm
 *   - Greedy Algorithms
 *   - Cut Property
 *   - Complete Graph
 *   - Implicit Graph
 *   - Bitwise XOR
 *   - Linear Search
 *   - Incremental State Update
 *   - Space Optimization
 *
 * Key Observations:
 *   - Each team represents a vertex.
 *   - Each possible match represents an undirected edge.
 *   - The weight of edge (u, v) is score[u] XOR score[v].
 *   - Every pair of teams can compete, forming a complete graph.
 *   - Exactly N - 1 matches are played in a valid tournament.
 *   - Every valid tournament corresponds to a spanning tree.
 *   - Every spanning tree can be converted into a valid
 *     tournament by repeatedly eliminating leaf vertices.
 *   - Maximizing the total tournament score is equivalent
 *     to constructing a Maximum Spanning Tree.
 *
 * Dense Prim:
 *   Instead of explicitly constructing all O(N^2) edges
 *   or maintaining a priority queue, compute edge weights
 *   on demand using bitwise XOR.
 *
 *   Maintain two arrays:
 *     visited[v]: Whether vertex v belongs to the current tree.
 *     key[v]: Maximum edge weight connecting vertex v
 *             to any vertex in the current tree.
 *
 * State Invariant:
 *   Let S be the set of vertices already included in the tree.
 *
 *   For every unvisited vertex v, once S is non-empty:
 *
 *       key[v] = max(score[u] XOR score[v]), for all u in S
 *
 *   After adding a new vertex u to S, update:
 *
 *       key[v] = max(key[v], score[u] XOR score[v])
 *
 *   This incremental update avoids recomputing all crossing
 *   edges at every iteration.
 *
 * Approach:
 *   1. Initialize key[] with 0 and visited[] with false.
 *   2. Repeat N times:
 *      - Perform a linear search to find an unvisited
 *        vertex u with the maximum key[u].
 *      - Mark vertex u as visited.
 *      - Add key[u] to the total answer.
 *      - Update key[v] for every remaining unvisited vertex
 *        using the XOR weight between u and v.
 *   3. Return the total weight of the Maximum Spanning Tree.
 *
 * Initialization:
 *   - All edge weights are non-negative because they are
 *     computed using bitwise XOR of non-negative team IDs.
 *   - The first selected vertex contributes zero cost.
 *   - The remaining N - 1 iterations select N - 1 edges.
 *   - The complete graph guarantees that all vertices
 *     can eventually be included in the spanning tree.
 *
 * Correctness:
 *   At every iteration after selecting the starting vertex,
 *   key[v] represents the maximum-weight edge connecting
 *   an unvisited vertex v to the current tree.
 *
 *   Selecting the unvisited vertex with the largest key
 *   is equivalent to selecting the maximum-weight edge
 *   crossing the cut between visited and unvisited vertices.
 *
 *   By the maximum-weight version of the Cut Property,
 *   this is a safe greedy choice.
 *
 *   Each selected edge introduces exactly one new vertex,
 *   preventing cycles and preserving connectivity.
 *
 *   After all N vertices are included, the selected N - 1
 *   edges form a Maximum Spanning Tree, maximizing the
 *   total tournament score.
 *
 * Complexity Analysis:
 *   - Number of implicit edges: O(N^2)
 *   - Number of iterations: O(N)
 *   - Linear vertex selection per iteration: O(N)
 *   - Key updates per iteration: O(N)
 *   - Edge weight calculation: O(1)
 *
 * Time Complexity: O(N^2)
 * Space Complexity: O(N)
 *
 * Comparison with Kruskal:
 *   Kruskal + DSU:
 *     Time:  O(N^2 log N)
 *     Space: O(N^2)
 *
 *   Dense Prim:
 *     Time:  O(N^2)
 *     Space: O(N)
 *
 *   Dense Prim eliminates explicit edge enumeration,
 *   edge sorting, DSU operations, and heap maintenance.
 *
 * General Applications:
 *   - Minimum / Maximum Spanning Tree on dense graphs
 *   - Implicit Complete Graphs
 *   - MST with XOR-based edge weights
 *   - MST with distance-based edge weights
 *   - On-demand edge weight calculation
 *   - Memory-efficient graph optimization
 *
 * Implementation: Dense Prim + Array + Linear Search
 * Language: C++17
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("superbull.in", "r", stdin); freopen("superbull.out", "w", stdout);
    ll n; cin >> n;
    vector<ll> score(n);
    for(auto &x : score)cin >> x;

    // Approach: Dense Prim (array + linear search) in place of Lazy Prim + Heap 
    // O(N^2) v/s O(N^2logN)

    ll ans = 0;
    vector<ll> key(n, 0); // this array to store the max weight of node u to add to Maximum Spanning Tree 
    vector<bool>visited(n, false); 
    for(ll i = 0; i < n; i++){ // expand to n-1 edges for Spanning Tree, as each update will add one vertex to the current MaxST
        ll u = -1;
        for(ll v = 0; v < n; v++){
            if(!visited[v] && (u == -1 || key[v] > key[u])) u = v; // linear search to find the best unvisited vertex
        }

        visited[u] = true;
        ans += key[u];
        
        // Update maximum connection weight
        for(ll v = 0; v < n; v++){
            if(!visited[v]) key[v] = max(key[v], score[u] ^ score[v]);
        }
    }
    cout << ans;
}
