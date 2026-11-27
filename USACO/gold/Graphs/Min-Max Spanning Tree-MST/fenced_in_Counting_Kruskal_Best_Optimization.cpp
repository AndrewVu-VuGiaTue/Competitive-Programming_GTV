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
 * Submission Status: AC (Accepted)
 * Implementation: Counting Kruskal without DSU
 * Optimization: Combinatorial Counting + State Compression
 *
 * Topics:
 *   - Graph Theory
 *   - Graph Modeling
 *   - Minimum Spanning Tree (MST)
 *   - Kruskal's Algorithm
 *   - Greedy Algorithms
 *   - Cut Property
 *   - Coordinate Compression
 *   - Weighted Grid Graph
 *   - Implicit Graph
 *   - Edge Grouping
 *   - Combinatorial Counting
 *   - Connected Components
 *   - Mathematical Invariants
 *   - State Compression
 *   - DSU Elimination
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
 *   - All vertical graph edges within the same column
 *     share the same weight dx[col].
 *
 *   - Individual edges do not need to be explicitly stored,
 *     generated, or processed using DSU.
 *
 *   - The number of successful unions contributed by a group
 *     depends only on the number of previously processed
 *     horizontal and vertical groups.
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
 *   Compressed coordinates represent the graph topology,
 *   while coordinate differences preserve actual edge weights.
 *
 * Graph Modeling:
 *   - Number of rows:    R = m + 1
 *   - Number of columns: C = n + 1
 *
 *   - Number of vertices:
 *        V = R * C = (n + 1) * (m + 1)
 *
 *   - Number of horizontal edges:
 *        E_horizontal = n * (m + 1)
 *
 *   - Number of vertical edges:
 *        E_vertical = m * (n + 1)
 *
 *   - Total number of edges:
 *        E = 2 * n * m + n + m
 *
 * Edge Grouping:
 *   Represent each row or column as a group of equal-weight
 *   edges instead of explicitly constructing the graph.
 *
 *        struct Group {
 *            ll cost;
 *            bool horizontal;
 *        };
 *
 *   Horizontal group:
 *     - Weight = dy[row]
 *     - Contains n horizontal edges.
 *
 *   Vertical group:
 *     - Weight = dx[col]
 *     - Contains m vertical edges.
 *
 *   Total number of groups:
 *        G = n + m + 2
 *
 * State Compression:
 *   Maintain only two variables:
 *
 *     r = Number of processed horizontal groups.
 *     c = Number of processed vertical groups.
 *
 *   Once at least one horizontal and one vertical group
 *   have been processed, all vertices lying on processed
 *   rows or columns belong to one large connected component.
 *
 *   This follows from the fact that every processed row
 *   intersects every processed column.
 *
 *   All remaining vertices are isolated singleton components.
 *
 *   Therefore, the connectivity information necessary to
 *   calculate the MST cost can be compressed into r and c,
 *   without maintaining individual vertices or DSU roots.
 *
 * Connected Component Invariant:
 *
 *   Case 1: r = 0 and c = 0
 *
 *       CC(0, 0) = R * C
 *
 *   Case 2: r > 0 and c = 0
 *
 *       CC(r, 0) = r + (R - r) * C
 *
 *   Case 3: r = 0 and c > 0
 *
 *       CC(0, c) = c + (C - c) * R
 *
 *   Case 4: r > 0 and c > 0
 *
 *       CC(r, c) = 1 + (R - r) * (C - c)
 *
 *   Each successful union reduces the number of connected
 *   components by exactly one.
 *
 *   Thus, the number of successful unions contributed by
 *   a group equals the decrease in the number of CCs.
 *
 * Combinatorial Counting - Horizontal Group:
 *
 *   When r > 0 and c > 0:
 *
 *     Successful unions
 *       = CC(r, c) - CC(r + 1, c)
 *       = (R - r) * (C - c)
 *         - (R - r - 1) * (C - c)
 *       = C - c
 *       = n + 1 - c
 *
 *   Contribution:
 *
 *       ans += cost * (n + 1 - c)
 *
 *   Then increment r.
 *
 * Combinatorial Counting - Vertical Group:
 *
 *   When r > 0 and c > 0:
 *
 *     Successful unions
 *       = CC(r, c) - CC(r, c + 1)
 *       = (R - r) * (C - c)
 *         - (R - r) * (C - c - 1)
 *       = R - r
 *       = m + 1 - r
 *
 *   Contribution:
 *
 *       ans += cost * (m + 1 - r)
 *
 *   Then increment c.
 *
 * Special Case - r == 0 or c == 0:
 *
 *   Before both orientations have been processed, there
 *   is no connected component formed by intersecting
 *   horizontal and vertical groups.
 *
 *   Groups of the same orientation form independent paths.
 *
 *   When the first perpendicular group appears, it connects
 *   previously independent components without creating cycles.
 *
 *   Therefore, every edge in the current group is accepted.
 *
 *   Horizontal group:
 *       Successful unions = n
 *       ans += cost * n
 *
 *   Vertical group:
 *       Successful unions = m
 *       ans += cost * m
 *
 *   The corresponding counter is incremented afterward.
 *
 * Approach:
 *   1. Sort fence coordinates and compute dx[] and dy[].
 *   2. Create n + m + 2 equal-weight edge groups.
 *   3. Sort all groups in non-decreasing order of weight.
 *   4. Initialize r = 0, c = 0, ans = 0.
 *   5. Process each group:
 *
 *      If the group is horizontal:
 *        - If r == 0 or c == 0:
 *            ans += cost * n
 *        - Otherwise:
 *            ans += cost * (n + 1 - c)
 *        - Increment r.
 *
 *      If the group is vertical:
 *        - If r == 0 or c == 0:
 *            ans += cost * m
 *        - Otherwise:
 *            ans += cost * (m + 1 - r)
 *        - Increment c.
 *
 *   6. Output the total MST weight.
 *
 * Correctness:
 *   Every graph edge belongs to exactly one group, and
 *   all edges within a group have identical weights.
 *
 *   Sorting groups by weight preserves the non-decreasing
 *   edge order required by Kruskal's Algorithm.
 *
 *   By the Cut Property, accepting an eligible minimum-weight
 *   edge connecting two different components is safe.
 *
 *   Instead of performing individual DSU operations,
 *   the connected component invariant determines exactly
 *   how many successful unions each group contributes.
 *
 *   Since every successful union decreases the number
 *   of connected components by one, the total number
 *   of accepted edges is:
 *
 *       V - 1 = (n + 1) * (m + 1) - 1
 *
 *   Thus, Counting Kruskal computes the same minimum
 *   total weight as standard Kruskal's Algorithm,
 *   without explicitly constructing the spanning tree.
 *
 *   Equal-weight groups may be processed in any order
 *   without affecting the optimal MST cost.
 *
 * Complexity Analysis:
 *   - Coordinate Sorting: O(n log n + m log m)
 *   - Distance Calculation: O(n + m)
 *   - Group Construction: O(n + m)
 *   - Group Sorting: O((n + m) log(n + m))
 *   - Processing Each Group: O(1)
 *   - Total Counting Operations: O(n + m)
 *
 * Time Complexity: O((n + m) log(n + m))
 * Space Complexity: O(n + m)
 *
 * Optimization Journey:
 *
 *   Version 1 - Explicit Kruskal + DSU (MLE):
 *     - Explicitly enumerate and store every graph edge.
 *     - Sort individual edges.
 *     - Use DSU to maintain connectivity.
 *     - Time:  O(V + E log E)
 *     - Space: O(V + E)
 *
 *   Version 2 - Grouped Kruskal + DSU:
 *     - Group edges sharing the same weight.
 *     - Sort groups instead of individual edges.
 *     - Generate edges on demand.
 *     - Retain DSU to maintain connectivity.
 *     - Time:  O(G log G + V + E * alpha(V))
 *     - Space: O(V + G)
 *
 *   Version 3 - Counting Kruskal (AC):
 *     - Preserve the greedy ordering of Kruskal.
 *     - Eliminate individual edge generation.
 *     - Eliminate DSU using mathematical invariants.
 *     - Compress connectivity states into two counters.
 *     - Calculate successful unions in O(1) per group.
 *     - Time:  O(G log G)
 *     - Space: O(G)
 *
 * Worst-Case Improvement (n = m = 2000):
 *   - Original vertices:       4,004,001
 *   - Original edges:          8,004,000
 *   - Equal-weight groups:         4,002
 *   - Connectivity counters:           2
 *
 * General Patterns and Applications:
 *   - Implicit Graph Modeling
 *   - Exploiting Repeated Edge Weights
 *   - Grouped Greedy Processing
 *   - Counting Successful Union Operations
 *   - State Compression through Mathematical Invariants
 *   - Replacing Data Structures with Mathematical Formulas
 *   - Avoiding Explicit Graph Construction
 *
 * Implementation: Counting Kruskal + Combinatorial Counting
 * Language: C++17
 */

// Group represents a set of edges sharing the same weight
// within a row or column of the grid graph.
struct Group{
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
        group.push_back({cost, true}); 
    }
    // Process column case
    for(ll col = 0; col < n + 1; col++){
        ll cost = dx[col];
        group.push_back({cost, false});
    }
    // now, the memory of group is only n + 1 + m + 1 -> n + m + 2 

    sort(group.begin(), group.end(), [](const Group &a, const Group &b){
        return a.cost < b.cost;
    }); // sort to prepare for DSU + Kruskal

    // This time using Kruskal + elimination of DSU + combinatorial counting
    // Suppose that there are already r rows and c columns have been processed
    // There are 2 cases in group: Horizontal (row) or Vertical (column)
    // 1st: n + 1 - c vertices have not been merged into MinST yet -> cost = dy[i] * (n + 1 - c) to be merged into MinST (n + 1 - c edges)
    // 2nd: n + 1 - r vertices have not been merged into MinST yet -> cost = dx[i] * (m + 1 - r) to be merged into MinST (m + 1 - r edges)
    // Edge case: r == 0 or c == 0
    // Example:
    // Provided that there are already two vertical lines have been processed when r == 0 -> cost_vertical = dx[i] * m, as m + 1 vertices (m edges) contributes to cost
    // Next, when the horizontal line first appears, n vertices on this horizontal line contributes cost_horizontal = dy[i] * n
    // This happend becasue there has not been any horizontal group to merge vertical CCs into one -> n horizontal edges are chosen without creating cycle

    // Start Kruskal + Combinatorial Counting
    ll r = 0; // the number of rows has been processed
    ll c = 0; // the number of columns has been processed
    ll ans = 0;
    for(auto [cost, horizontal] : group){
        if(horizontal){
            if(r == 0 || c == 0) ans += cost * n;
            else ans += cost * (n + 1 - c);
            r++;
        }
        else{
            if(r == 0 || c == 0) ans += cost * m;
            else ans += cost * (m + 1 - r);
            c++;
        }
    }
    cout << ans;
}

