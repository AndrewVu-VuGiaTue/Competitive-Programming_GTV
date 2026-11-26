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
 * Problem: Fenced In
 * Contest: USACO 2016 February - Gold
 * Problem ID: 623
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=623
 *
 * Submission Status: MLE (Memory Limit Exceeded) (9 / 10 test passed ~ failed on test 10)
 * Implementation: Baseline - Explicit Kruskal + DSU
 *
 * Topics:
 *   - Graph Theory
 *   - Graph Modeling
 *   - Minimum Spanning Tree (MST)
 *   - Kruskal's Algorithm
 *   - Disjoint Set Union (DSU)
 *   - Coordinate Compression
 *   - Weighted Grid Graph
 *   - 2D to 1D Index Mapping
 *   - Explicit Edge Enumeration
 *   - Greedy Algorithms
 *   - Cut Property
 *   - Path Compression
 *   - Union by Size
 *
 * Key Observations:
 *   - Each rectangular region represents a vertex.
 *   - Two adjacent regions share an undirected weighted edge.
 *   - The edge weight represents the length of the fence
 *     separating the two corresponding regions.
 *   - Removing a fence segment is equivalent to connecting
 *     two adjacent vertices in the graph.
 *   - Making all regions mutually reachable with minimum
 *     removal cost is equivalent to constructing an MST.
 *
 * Coordinate Compression:
 *   1. Include the boundaries 0 and A in the x-coordinate array.
 *   2. Include the boundaries 0 and B in the y-coordinate array.
 *   3. Sort both coordinate arrays.
 *   4. Calculate the distances between consecutive coordinates:
 *
 *        dx[i] = x[i + 1] - x[i]
 *        dy[j] = y[j + 1] - y[j]
 *
 *   Compressed indices determine the topology of the graph,
 *   while original coordinate differences preserve edge weights.
 *
 * Graph Construction:
 *   - Number of columns: n + 1
 *   - Number of rows:    m + 1
 *   - Number of vertices:
 *
 *        V = (n + 1) * (m + 1)
 *
 *   - Convert a 2D region into a unique 1D vertex ID:
 *
 *        id(row, col) = row * (n + 1) + col
 *
 *   - Horizontal graph edges:
 *        Connect (row, col) and (row, col + 1).
 *        Weight = dy[row].
 *        Number of edges = n * (m + 1).
 *
 *   - Vertical graph edges:
 *        Connect (row, col) and (row + 1, col).
 *        Weight = dx[col].
 *        Number of edges = m * (n + 1).
 *
 *   - Total number of edges:
 *
 *        E = n * (m + 1) + m * (n + 1)
 *          = 2 * n * m + n + m
 *
 * Approach:
 *   1. Sort the fence coordinates and compute dx[] and dy[].
 *   2. Explicitly enumerate all horizontal and vertical edges.
 *   3. Sort all edges in non-decreasing order of weight.
 *   4. Initialize DSU with V separate connected components.
 *   5. Process edges using Kruskal's Algorithm:
 *      - Merge endpoints belonging to different components.
 *      - Add the corresponding edge weight to the answer.
 *      - Skip edges whose endpoints are already connected.
 *   6. Stop after V - 1 successful unions.
 *
 * Correctness:
 *   Every valid fence removal plan corresponds to a connected
 *   subgraph of the weighted grid graph.
 *
 *   Since all fence lengths are positive, redundant edges
 *   forming cycles can be removed without losing connectivity.
 *   Therefore, an optimal solution is a spanning tree.
 *
 *   Kruskal's Algorithm selects safe edges according to the
 *   Cut Property, while DSU prevents cycles.
 *
 *   Thus, the resulting Minimum Spanning Tree represents
 *   the minimum total length of fences that must be removed.
 *
 * Complexity Analysis:
 *   - Coordinate Sorting: O(n log n + m log m)
 *   - Distance Calculation: O(n + m)
 *   - Edge Enumeration: O(E)
 *   - Edge Sorting: O(E log E)
 *   - DSU Initialization: O(V)
 *   - DSU Operations: O(E * alpha(V)) amortized
 *
 * Time Complexity: O(V + E log E)
 * Space Complexity: O(V + E)
 *
 * When both n and m are large:
 *   - Time Complexity: O(n * m * log(n * m))
 *   - Space Complexity: O(n * m)
 *
 * Performance Limitation - MLE:
 *   At the maximum constraints n = m = 2000:
 *
 *     V = 4,004,001 vertices
 *     E = 8,004,000 edges
 *
 *   This implementation explicitly stores every edge using
 *   three long long variables (u, v, cost).
 *
 *   Approximate memory consumption:
 *     - Edge list:   183.2 MiB
 *     - DSU parent:   30.5 MiB
 *     - DSU size:     30.5 MiB
 *     - Total:      244.3 MiB
 *
 *   The explicit edge list is the primary memory bottleneck.
 *   Sorting approximately 8 million edges also introduces
 *   significant computational overhead.
 *
 *   Although the algorithm is logically correct, this
 *   implementation receives Memory Limit Exceeded (MLE)
 *   and is retained as a baseline for further optimization.
 *
 * Optimization Direction - Grouped Kruskal:
 *   - All horizontal edges within the same row have
 *     identical weight dy[row].
 *
 *   - All vertical edges within the same column have
 *     identical weight dx[col].
 *
 *   - Instead of storing every individual edge, represent
 *     each row or column as a group of equal-weight edges.
 *
 *   - Sort only the n + m + 2 groups by weight.
 *
 *   - Generate individual edges on demand while processing
 *     each group and immediately perform DSU operations.
 *
 *   - This avoids explicit edge storage and eliminates
 *     the need to sort O(n * m) individual edges.
 *
 *   Expected complexity after optimization:
 *     Time:  O(n log n + m log m + V + E * alpha(V))
 *     Space: O(V + n + m)
 *
 * Further Optimization:
 *   Exploit the structure of the grid to count successful
 *   unions directly, eliminating DSU entirely.
 *
 *   Target complexity:
 *     Time:  O(n log n + m log m)
 *     Space: O(n + m)
 *
 * Language: C++17
 */

// DSU struct to merge difference Connected Components
struct DSU{
    vector<ll>parent, sz;

    // Constructor
    DSU (ll n) : parent(n), sz(n, 1){
        for(ll i = 0; i < n; i++)parent[i] = i;
    }

    // function to find root of a CC
    ll find(ll u){
        if(parent[u] == u)return u;
        return parent[u] = find(parent[u]); // return the root of a CC containing node u and assign them with parent[u]
    }

    // merge two CCs
    bool unite(ll u, ll v){
        u = find(u); v = find(v);
        if(u == v)return false; // already belong to the same CC -> cannot merge
        if(sz[u] < sz[v])swap(u, v); // prioritizing merge the smaller CC into the large one
        sz[u] += sz[v];
        parent[v] = u;
        return true;
    }
};

// Struct Edge to contain the information about an edge
struct Edge{
    ll u, v;
    ll cost;
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("fencedin.in", "r", stdin); freopen("fencedin.out", "w", stdout);
    ll A, B, n, m; cin >> A >> B >> n >> m;
    vector<ll> x(n + 2), y(m + 2); // vertical and horizontal fences
    for(ll i = 0; i < n; i++)cin >> x[i];
    for(ll i = 0; i < m; i++)cin >> y[i];
    x[n] = 0; x[n + 1] =  A; // 0 is the lower limit for the vertical fence, A is the upper
    y[m] = 0; y[m + 1] =  A; // 0 is the lower limit for the horizontal fence, B is the upper

    // Treat each rectangular created by fences as node -> merge all nodes in a CC
    // For example:
    // 12
    // 34
    // This is an example for one vertical fence and one horizontal fence -> creating 4 regions
    // -> Using coordinate Compression to label each node -> Then, using DSU + Kruskal to build a MinST

    // Coordinate Compression
    auto id = [&](ll i, ll j){
        return i * (n + 1) + j;
    };

    // Connect node (i, j) and (i, j + 1) -> remove vertical fence lying between them 
    // -> cost = y[k+1] - y[k], as the length of this vertical fence depends on the distance between two continuous horizontal fences
    // Connect node (i, j) and (i + 1, j) is also the same in reasoning, but the cost = x[k+1] - x[k]
    // -> Compute dx, dy for cost -> need to sort x and y first 
    sort(x.begin(), x.end()); sort(y.begin(), y.end());
    vector<ll> dx(n + 1), dy(m + 1);
    for(ll i = 1; i < n + 2; i++)dx[i - 1] = x[i] - x[i - 1]; 
    for(ll i = 1; i < m + 2; i++)dy[i - 1] = y[i] - y[i - 1];
    
    // Start labelling
    vector<Edge> edge;
    edge.reserve(n * (m + 1) + m * (n + 1)); // prevent too many times of re-allocation
    // construct edge between (i, j) and (i, j + 1) 
    ll row = 0;
    ll idx = 0; // index of dy
    while(row < m + 1){ // m + 1 iterations of the outer loop * n edges created in each iteration -> n * (m + 1) edges contribution
        ll cost = dy[idx];
        for(ll i = 0; i < n; i++){
            ll u = id(row, i);
            ll v = id(row, i + 1);
            edge.push_back({u, v, cost});
        }
        idx++; row++;
    }

    // construct edge between (i, j) and (i + 1, j)
    ll col = 0; 
    idx = 0; // index of dx
    while(col < n + 1){ // m * (n + 1) edges contribution
        ll cost = dx[idx];
        for(ll i = 0; i < m; i++){
            ll u = id(i, col);
            ll v = id(i + 1, col);
            edge.push_back({u, v, cost});
        }
        idx++; col++;
    }

    // sort to start DSU + Kruskal
    sort(edge.begin(), edge.end(), [](const Edge &a, const Edge &b){
        return a.cost < b.cost;
    });

    // start constructing MinST
    ll ans = 0;
    ll num_edge = 0; // number of edges that has already been processed into MST
    DSU dsu((n + 1) * (m + 1)); // (n + 1) * (m + 1) regions
    for(ll i = 0; i < (ll) edge.size(); i++){
        if(num_edge == (n + 1) * (m + 1) - 1)break; // (n + 1) * (m + 1) - 1 edges have already been used to build MST -> break to prevent redundant unite operations
        auto [u, v, cost] = edge[i];
        if(dsu.unite(u, v)){
            ans += cost;
            num_edge++;
        }
    }
    cout << ans;
}

