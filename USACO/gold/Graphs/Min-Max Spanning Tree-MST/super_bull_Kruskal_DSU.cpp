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
 *   - Kruskal's Algorithm
 *   - Disjoint Set Union (DSU)
 *   - Greedy Algorithms
 *   - Complete Graph
 *   - Bitwise XOR
 *   - Cut Property
 *   - Connected Components
 *   - Path Compression
 *   - Union by Size
 *
 * Key Observations:
 *   - Each team represents a vertex.
 *   - Each possible match represents an undirected edge.
 *   - The weight of edge (i, j) is score[i] XOR score[j].
 *   - Every pair of teams can compete, forming a complete graph.
 *   - Exactly N - 1 matches are played in a valid tournament.
 *   - Every valid tournament corresponds to a spanning tree.
 *   - Every spanning tree can represent a valid tournament
 *     by eliminating leaf vertices until only the root remains.
 *   - Maximizing the total tournament score is equivalent
 *     to constructing a Maximum Spanning Tree.
 *
 * Approach:
 *   1. Enumerate all N * (N - 1) / 2 possible edges.
 *   2. Calculate each edge weight using bitwise XOR.
 *   3. Sort all edges in non-increasing order of weight.
 *   4. Initialize DSU with N separate connected components.
 *   5. Iterate through the sorted edges:
 *      - If the endpoints belong to different components,
 *        merge them and add the edge weight to the answer.
 *      - Otherwise, skip the edge to avoid forming a cycle.
 *   6. Return the total weight of the Maximum Spanning Tree.
 *
 * Correctness:
 *   By the maximum-weight version of the Cut Property,
 *   selecting the heaviest edge connecting two different
 *   components is a safe greedy choice.
 *
 *   DSU prevents cycles while Kruskal gradually merges
 *   all connected components into a single spanning tree.
 *   Since the underlying graph is complete, a spanning
 *   tree is guaranteed to exist.
 *
 *   Therefore, the resulting Maximum Spanning Tree gives
 *   the maximum possible tournament score.
 *
 * Complexity Analysis:
 *   - Number of edges: M = N * (N - 1) / 2 = O(N^2)
 *   - Edge Enumeration: O(N^2)
 *   - Edge Sorting: O(N^2 log N)
 *   - DSU Operations: O(N^2 * alpha(N)) amortized
 *
 * Time Complexity: O(N^2 log N)
 * Space Complexity: O(N^2)
 *
 * Alternative Approach:
 *   Dense Prim's Algorithm on an implicit complete graph:
 *   - Time Complexity: O(N^2)
 *   - Space Complexity: O(N)
 *   - No explicit edge enumeration or sorting required.
 *
 * Implementation: Maximum Kruskal + DSU
 * Language: C++17
 */

// struct Edge to store the information of an edge
struct Edge{
    ll a, b; // team a and team b -> treat as a path between node a and node b
    ll point; // point of that match -> a ^ b
};

// DSU for Kruskal + DSU -> construct Maximum Spanning Tree, as the problem requires maximum point
struct DSU{
    vector<ll>parent, sz;
    // Constructor
    DSU(ll n) : parent(n), sz(n, 1){
        for(ll i = 0; i < n; i++)parent[i] = i;
    }

    // find the root of the Connected Component to which node u belongs
    ll find(ll u){
        if(parent[u] == u)return u;
        return parent[u] = find(parent[u]);
    }

    // merge two Connected Components
    bool unite(ll u, ll v){
        u = find(u);
        v = find(v);
        if(u == v) return false; // already belong to the same CC -> cannot merge
        if(sz[u] < sz[v])swap(u, v); // prioritize merge the smaller CC into the larger
        sz[u] += sz[v];
        parent[v] = u;
        return true;
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("superbull.in", "r", stdin); freopen("superbull.out", "w", stdout);
    ll n; cin >> n;
    vector<ll> score(n);
    for(auto &x : score)cin >> x;

    // Enumerate all possible edge as N <= 2000 -> nC2 (~ n^2) edges -> still satisfy the constraints
    // An edge is defined as a match between team a and team b
    vector<Edge> edge;
    for(ll i = 0; i < n; i++){
        for(ll j = i + 1; j < n; j++)edge.push_back({i, j, score[i] ^ score[j]});
    }
    
    // Maximum Spanning Tree as the problem demands the largest possible point
    sort(edge.begin(), edge.end(), [](const Edge &a, const Edge &b){
        return a.point > b.point;
    });
    // Kruskal + DSU for Maximum Spanning Tree
    ll ans = 0; // max point
    ll num_edge = 0; // the number of edges that has already been processed
    DSU dsu(n);
    for(auto &e : edge){
        if(num_edge == n - 1) break; // Stop early to prevent redundant DSU operations
        auto [u, v, point] = e;
        if(dsu.unite(u, v)){
            ans += point;
            num_edge++;
        }
    }
    cout << ans;
}