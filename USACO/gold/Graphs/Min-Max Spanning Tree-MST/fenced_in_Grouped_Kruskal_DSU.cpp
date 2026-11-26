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
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=623 (10 / 10 passed test)
 *
 * Implementation: Grouped Kruskal + DSU 
 * Optimization: On-demand Edge Generation
 *
 * Topics:
 *   - Graph Theory
 *   - Graph Modeling
 *   - Minimum Spanning Tree (MST)
 *   - Kruskal's Algorithm
 *   - Disjoint Set Union (DSU)
 *   - Coordinate Compression
 *   - Weighted Grid Graph
 *   - Implicit Graph
 *   - 2D to 1D Index Mapping
 *   - Edge Grouping
 *   - On-demand Edge Generation
 *   - Greedy Algorithms
 *   - Cut Property
 *   - Path Compression
 *   - Union by Size
 *   - Memory Optimization
 *
 * Key Observations:
 *   - Each rectangular region represents a vertex.
 *   - Each fence segment separating two adjacent regions
 *     represents an undirected weighted edge.
 *   - The edge weight is the length of the fence segment.
 *   - Minimizing the total length of removed fences while
 *     connecting all regions is equivalent to finding an MST.
 *
 *   - All horizontal graph edges within the same row
 *     share the same weight dy[row].
 *
 *   - All vertical graph edges within the same column
 *     share the same weight dx[col].
 *
 *   - Therefore, individual edges do not need to be stored
 *     or sorted explicitly before running Kruskal.
 *
 * Coordinate Compression:
 *   1. Include boundaries 0 and A in the x-coordinate array.
 *   2. Include boundaries 0 and B in the y-coordinate array.
 *   3. Sort both coordinate arrays.
 *   4. Compute distances between consecutive coordinates:
 *
 *        dx[i] = x[i + 1] - x[i]
 *        dy[j] = y[j + 1] - y[j]
 *
 *   Compressed indices represent the graph topology,
 *   while coordinate differences preserve actual edge weights.
 *
 * Graph Modeling:
 *   - Number of columns: n + 1
 *   - Number of rows:    m + 1
 *
 *   - Number of vertices:
 *
 *        V = (n + 1) * (m + 1)
 *
 *   - Number of horizontal edges:
 *
 *        E_horizontal = n * (m + 1)
 *
 *   - Number of vertical edges:
 *
 *        E_vertical = m * (n + 1)
 *
 *   - Total number of edges:
 *
 *        E = 2 * n * m + n + m
 *
 *   - Convert a 2D region to a unique 1D vertex ID:
 *
 *        id(row, col) = row * (n + 1) + col
 *
 * Edge Grouping:
 *   Instead of explicitly storing all E individual edges,
 *   represent equal-weight edges using a Group structure:
 *
 *        struct Group {
 *            ll idx;
 *            ll cost;
 *            bool horizontal;
 *        };
 *
 *   Horizontal group:
 *     - idx represents the row index.
 *     - cost = dy[idx].
 *     - Contains n horizontal edges.
 *
 *   Vertical group:
 *     - idx represents the column index.
 *     - cost = dx[idx].
 *     - Contains m vertical edges.
 *
 *   Total number of groups:
 *
 *        G = (n + 1) + (m + 1)
 *          = n + m + 2
 *
 * Approach:
 *   1. Perform coordinate compression and compute dx[], dy[].
 *   2. Create one horizontal group for each row.
 *   3. Create one vertical group for each column.
 *   4. Sort all groups in non-decreasing order of weight.
 *   5. Initialize DSU with V separate connected components.
 *   6. Process each group in sorted order:
 *
 *      For a horizontal group:
 *        - Generate edges between (idx, col)
 *          and (idx, col + 1) on demand.
 *
 *      For a vertical group:
 *        - Generate edges between (row, idx)
 *          and (row + 1, idx) on demand.
 *
 *      For every generated edge:
 *        - Merge its endpoints using DSU.
 *        - If the union succeeds, add the group cost
 *          to the total MST weight.
 *        - Otherwise, skip the edge to prevent cycles.
 *
 *   7. Return the total weight of the MST.
 *
 * Correctness:
 *   Every individual edge belongs to exactly one group.
 *   All edges within a group have identical weights.
 *
 *   Processing groups in non-decreasing order of weight
 *   guarantees that individual edges are also processed
 *   in non-decreasing order of weight.
 *
 *   Therefore, Grouped Kruskal preserves the same greedy
 *   ordering as standard Kruskal's Algorithm.
 *
 *   By the Cut Property, each minimum-weight edge connecting
 *   two different components is safe to include in an MST.
 *
 *   DSU prevents cycles and maintains connectivity across
 *   all previously processed groups.
 *
 *   Consequently, generating edges on demand instead of
 *   storing them explicitly does not affect correctness.
 *
 * Complexity Analysis:
 *   Let:
 *     V = (n + 1) * (m + 1)
 *     E = 2 * n * m + n + m
 *     G = n + m + 2
 *
 *   - Coordinate Sorting: O(n log n + m log m)
 *   - Distance Calculation: O(n + m)
 *   - Group Construction: O(G)
 *   - Group Sorting: O(G log G)
 *   - DSU Initialization: O(V)
 *   - On-demand Edge Generation: O(E)
 *   - DSU Operations: O(E * alpha(V)) amortized
 *
 * Time Complexity:
 *   O(G log G + V + E * alpha(V))
 *
 * Space Complexity:
 *   O(V + G)
 *
 * When both n and m are large:
 *   Time:  O((n + m) log(n + m) + n * m * alpha(n * m))
 *   Space: O(n * m)
 *
 * Optimization over Explicit Kruskal:
 *   The previous implementation explicitly enumerated
 *   and sorted every edge, resulting in MLE.
 *
 *   At n = m = 2000:
 *
 *     Number of vertices:         4,004,001
 *     Number of individual edges: 8,004,000
 *     Number of groups:               4,002
 *
 *   Explicit Kruskal:
 *     - Sort approximately 8 million edges.
 *     - Edge storage: approximately 183.2 MiB.
 *     - Main memory usage: approximately 244.3 MiB.
 *
 *   Grouped Kruskal:
 *     - Sort only 4,002 groups.
 *     - Group storage: approximately 93.8 KiB.
 *     - Main memory usage: approximately 61.2 MiB.
 *
 *   This optimization eliminates explicit edge storage
 *   and individual edge sorting while preserving the
 *   correctness of standard Kruskal's Algorithm.
 *
 * Remaining Bottleneck:
 *   - Every individual edge is still generated and processed.
 *   - DSU still requires O(n * m) memory.
 *
 * Further Optimization - Counting Kruskal:
 *   Exploit the structure of the grid graph to calculate
 *   the number of successful unions contributed by each
 *   group without explicitly generating its edges.
 *
 *   Instead of performing individual DSU operations:
 *
 *        ans += group_cost * successful_unions;
 *
 *   This would eliminate both edge enumeration and DSU.
 *
 *   Target Time Complexity: O(n log n + m log m + n + m)
 *   Target Space Complexity: O(n + m)
 *
 * Language: C++17
 */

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

// Struct Group to contain the information about different nodes that share the same cost -> merge them into a Group (row/column)
struct Group{
    ll idx;
    ll cost;
    bool horizontal;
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
    y[m] = 0; y[m + 1] =  B; // 0 is the lower limit for the horizontal fence, B is the upper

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
    
    // Start labelling Group
    vector<Group> group;
    // Process row case first
    for(ll row = 0; row < m + 1; row++){
        ll cost = dy[row];
        group.push_back({row, cost, true}); 
    }
    // Process column case
    for(ll col = 0; col < n + 1; col++){
        ll cost = dx[col];
        group.push_back({col, cost, false});
    }
    // now, the memory of group is only n + 1 + m + 1 -> n + m + 2 

    sort(group.begin(), group.end(), [](const Group &a, const Group &b){
        return a.cost < b.cost;
    }); // sort to prepare for DSU + Kruskal

    // DSU + Kruskal to construct MST on group -> generate edge on demand
    // Grouped DSU + Kruskal
    ll ans = 0;
    DSU dsu((n + 1) * (m + 1));
    for(auto [idx, cost, horizontal] : group){
        if(horizontal){ 
            ll row = idx;
            for(ll col = 0; col < n; col++){
                ll u = id(row, col); 
                ll v = id(row, col + 1); // use coordinate compression to generate edge + cost on demand 
                if(dsu.unite(u, v)) ans += cost;
            }
        }
        else{
            ll col = idx;
            for(ll row = 0; row < m; row++){
                ll u = id(row, col);
                ll v = id(row + 1, col);
                if(dsu.unite(u, v)) ans += cost;
            }
        }
    }
    cout << ans;
}

