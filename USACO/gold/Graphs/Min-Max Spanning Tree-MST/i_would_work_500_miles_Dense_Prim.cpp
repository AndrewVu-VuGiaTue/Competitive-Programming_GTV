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
 * Problem: I Would Walk 500 Miles
 * Contest: USACO 2019 US Open - Gold
 * Problem ID: 946
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=946
 *
 * Implementation: Version 1 - Dense Prim + K-Clustering
 *
 * Topics:
 *   - Graph Theory
 *   - Graph Modeling
 *   - Minimum Spanning Tree (MST)
 *   - Dense Prim's Algorithm
 *   - Maximum Spacing K-Clustering
 *   - Maximin Optimization
 *   - Greedy Algorithms
 *   - Cut Property
 *   - Connected Components
 *   - Implicit Complete Graph
 *   - Modular Arithmetic
 *   - On-demand Edge Weight Calculation
 *   - Linear Search
 *
 * Graph Modeling:
 *   - Each cow represents a vertex.
 *   - Every pair of cows forms an undirected weighted edge.
 *   - The underlying graph is a complete graph.
 *
 *   For i < j, the edge weight is defined as:
 *
 *     w(i, j) = (2019201913 * i + 2019201949 * j)
 *               % 2019201997
 *
 *   Number of vertices: N
 *   Number of implicit edges: N * (N - 1) / 2
 *
 * Objective:
 *   Partition N cows into exactly K non-empty groups
 *   such that the minimum edge weight between vertices
 *   belonging to different groups is maximized.
 *
 *     M = min(w(u, v)) for group[u] != group[v]
 *
 *   The objective is to maximize M.
 *
 * Key Observations:
 *   - If two vertices have a small edge weight between them,
 *     placing them in different groups limits the answer.
 *
 *   - Therefore, smaller edges should be prioritized when
 *     merging vertices into the same connected component.
 *
 *   - This behavior corresponds to Kruskal's Algorithm,
 *     which processes edges in non-decreasing weight order.
 *
 *   - Initially, there are N separate connected components.
 *   - After N - K successful unions, exactly K components
 *     remain.
 *
 *   - The next minimum-weight edge connecting two different
 *     components determines the maximum possible spacing.
 *
 *   - Equivalently, construct an MST and remove its K - 1
 *     largest edges.
 *
 *   - The smallest removed edge is the optimal value M.
 *
 * Why Dense Prim:
 *   The graph is complete, containing O(N^2) edges.
 *
 *   Explicit Kruskal would require:
 *     Time:  O(N^2 log N)
 *     Space: O(N^2)
 *
 *   Since edge weights can be calculated directly from
 *   vertex indices, explicit graph construction is unnecessary.
 *
 *   Dense Prim uses linear vertex selection and incremental
 *   key updates instead of sorting edges or maintaining a heap.
 *
 *   This reduces the complexity to:
 *     Time:  O(N^2)
 *     Space: O(N)
 *
 * Dense Prim State Invariant:
 *   Let S be the set of vertices already included in the tree.
 *
 *   For every unvisited vertex v, once S is non-empty:
 *
 *       key[v] = min(w(u, v)), for all u in S
 *
 *   After adding a new vertex u to the tree:
 *
 *       key[v] = min(key[v], w(u, v))
 *
 *   This incremental update avoids recomputing all edges
 *   crossing the cut between visited and unvisited vertices.
 *
 * Approach:
 *   1. Initialize key[] with INF and visited[] with false.
 *   2. Set key[0] = 0 to select the starting vertex.
 *   3. Repeat N times:
 *
 *      - Perform a linear search to find an unvisited
 *        vertex u with the minimum key[u].
 *
 *      - Mark vertex u as visited.
 *
 *      - Except for the starting vertex, store key[u]
 *        in the MST edge-weight array.
 *
 *      - For every remaining unvisited vertex v:
 *
 *          key[v] = min(key[v], w(u, v))
 *
 *   4. Sort the N - 1 selected MST edge weights
 *      in non-decreasing order.
 *
 *   5. Conceptually remove the K - 1 largest edges,
 *      leaving N - K edges and exactly K components.
 *
 *   6. Return the smallest removed edge:
 *
 *          answer = mst[N - K]
 *
 *      using zero-based indexing.
 *
 * Correctness - Dense Prim:
 *   At every iteration, selecting the unvisited vertex
 *   with the minimum key is equivalent to selecting
 *   the minimum-weight edge crossing the cut between
 *   visited and unvisited vertices.
 *
 *   By the Cut Property, this edge is safe to include
 *   in a Minimum Spanning Tree.
 *
 *   Each selected edge introduces exactly one new vertex,
 *   preventing cycles and preserving connectivity.
 *
 *   After all N vertices are visited, the N - 1 selected
 *   edges form an MST.
 *
 * Correctness - Maximum Spacing K-Clustering:
 *   Let the sorted MST edge weights be:
 *
 *       e[0] <= e[1] <= ... <= e[N - 2]
 *
 *   Define:
 *
 *       t = e[N - K]
 *
 *   Removing the K - 1 largest edges leaves exactly
 *   K connected components.
 *
 *   By the MST exchange property, no edge connecting
 *   two different resulting components can have weight
 *   strictly smaller than t.
 *
 *   Otherwise, replacing a removed MST edge on the
 *   corresponding path would produce a spanning tree
 *   with a smaller total weight, contradicting optimality.
 *
 *   Therefore, a spacing of t is achievable.
 *
 *   Suppose a partition into K groups achieves M > t.
 *
 *   Every edge with weight <= t must then connect
 *   vertices belonging to the same group.
 *
 *   However, the first N - K + 1 MST edges all have
 *   weight <= t and reduce the number of connected
 *   components to K - 1.
 *
 *   Consequently, forming K non-empty groups while
 *   maintaining M > t is impossible.
 *
 *   Hence:
 *
 *       Optimal M = mst[N - K]
 *
 * Implementation Details:
 *   - Vertex indices are zero-based internally.
 *   - Convert indices to one-based when calculating weights.
 *   - Swap endpoints if i > j to preserve the condition i < j.
 *   - Use long long to prevent arithmetic overflow.
 *   - Calculate edge weights on demand.
 *   - Update key[] only for unvisited vertices.
 *   - Exclude the starting vertex from the MST weight array.
 *   - Sort the selected MST weights because Prim does not
 *     necessarily select edges in non-decreasing order.
 *
 * Complexity Analysis:
 *   - Initialization: O(N)
 *   - Number of Prim iterations: O(N)
 *   - Linear vertex selection per iteration: O(N)
 *   - Key updates per iteration: O(N)
 *   - Edge weight calculation: O(1)
 *   - Sorting MST edge weights: O(N log N)
 *   - Answer extraction: O(1)
 *
 * Time Complexity: O(N^2)
 * Space Complexity: O(N)
 *
 * Further Optimization - Version 2:
 *   Exploit the special constants in the weight formula.
 *
 *   Let P = 2019201997.
 *
 *       2019201913 = P - 84
 *       2019201949 = P - 48
 *
 *   Under the given constraints, the modular expression
 *   can be simplified to:
 *
 *       w(i, j) = P - 84 * i - 48 * j
 *
 *   for i < j.
 *
 *   Investigate the monotonicity of edge weights and apply
 *   the Cut Property to determine the structure of the MST
 *   without explicitly running Prim or Kruskal.
 *
 *   Target Time Complexity: O(1)
 *   Target Space Complexity: O(1)
 *
 * General Patterns and Applications:
 *   - Maximum Spacing K-Clustering
 *   - Maximize the Minimum Optimization
 *   - MST Edge Removal
 *   - Minimum Spanning Forest
 *   - Implicit Complete Graphs
 *   - Dense Prim with On-demand Edge Weights
 *   - Mathematical Optimization of Graph Algorithms
 *
 * Language: C++17
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("walk.in", "r", stdin); freopen("walk.out", "w", stdout);
    ll n, k; cin >> n >> k;

    // calculate the distance between cow i and cow j
    auto distance = [&](ll i, ll j){
        if(i > j)swap(i, j); // the formula only applies to the case i < j
        return (2019201913LL * i + 2019201949LL * j) % 2019201997LL;
    };

    // The problems requires to maximize the minimum
    // the minimum is defined as: min w(u, v) with group[u] != group[v] (belonging to different Connected Compnents)
    // Kruskal Perspective before implementation:
    // Suppose that the weight between two cows is very small 
    // -> want to merge them into the samce CC, as if they belong to different CCs, the max cost is limited by this small weight
    // -> want to move these small weights into a group
    // -> this behavior is the same as sorted edge in an ascending order with respective to cost (Kruskal) to merge them into same CC

    // Initally, N Connected Components -> only K Connected Components leftover -> N - K successful union
    // The next smallest weight to connect two different CCs is the optimal value M
    // -> remove K - 1 weight from the MinST gives the answer at the smallest weight
    
    vector<ll> key(n, INF); // key to store the min cost to add to a MinST
    key[0] = 0; // starting vertex does not contribute any cost

    vector<ll> mst; // used to store the min weight added to the MinST
    mst.reserve(n - 1); // prevent re-allocation + only n - 1 weight accepted
    
    vector<bool> visited(n, false); // visited or not

    // Dense Prim for this problem (conserve memory + time) (O (n^2))
    for(ll i = 0; i < n; i++){ // n - 1 edges to form a MinST
        ll u = -1;
        for(ll v = 0; v < n; v++){
            if(!visited[v] && (u == -1 || key[v] < key[u])) u = v; // linear search to find the best unvisited vertex
        }

        visited[u] = true;
        if(i != 0) mst.push_back(key[u]);

        for(ll v  = 0; v < n; v++){
            if(!visited[v]){ // only consider the "has-not-been-added" vertices
                ll cost = distance(u + 1, v + 1);
                key[v] = min(key[v], cost); // Update minimum connection weight
            }
        }
    }
    // sort to remove the last K - 1 weight
    sort(mst.begin(), mst.end());
    cout << mst[n - k]; // the next min value (optimal M) or min value in K - 1 weight removed
}
