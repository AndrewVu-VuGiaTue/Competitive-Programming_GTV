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
 * Problem: Road Reparation
 * Source: CSES Problem Set - Graph Algorithms
 * Problem ID: 1675
 * Link: https://cses.fi/problemset/task/1675
 *
 * Topics:
 *   - Graph Theory
 *   - Minimum Spanning Tree (MST)
 *   - Kruskal's Algorithm
 *   - Disjoint Set Union (DSU)
 *   - Greedy Algorithms
 *   - Connected Components
 *   - Cut Property
 *   - Cycle Detection
 *   - Path Compression
 *   - Union by Size
 *
 * Approach:
 *   1. Initialize N vertices as N separate connected components.
 *   2. Sort all edges by increasing weight.
 *   3. Iterate through the sorted edges:
 *      - If the endpoints belong to different CCs, merge them
 *        using DSU and add the edge weight to the total cost.
 *      - Otherwise, skip the edge to avoid forming a cycle.
 *   4. Stop after N - 1 successful unions.
 *   5. If fewer than N - 1 edges are accepted, the graph is
 *      disconnected and no spanning tree exists.
 *
 * Key Observations:
 *   - Every successful union reduces the number of CCs by one.
 *   - CC = N - number of accepted edges.
 *   - Kruskal gradually merges a forest into a single tree.
 *   - The Cut Property guarantees the greedy choice is safe.
 *   - An MST is not necessarily unique, but all MSTs have
 *     the same minimum total weight.
 *
 * Correctness:
 *   By the Cut Property, the minimum-weight edge connecting
 *   two different components is safe to include in an MST.
 *   DSU prevents cycles, while sorting guarantees that edges
 *   are considered in non-decreasing order of weight.
 *
 * Time Complexity: O(N + M log M)
 *   - DSU Initialization: O(N)
 *   - Edge Sorting: O(M log M)
 *   - DSU Operations: O(M * alpha(N)) amortized
 *
 * Space Complexity: O(N + M)
 *
 * Implementation: Kruskal + DSU
 * Language: C++17
 */

// Struct DSU to manage Connected Components
struct DSU{
    vector<ll> parent, sz;
    // Constructor
    DSU(ll n) : parent(n), sz(n, 1){
        for(ll i = 0; i < n; i++)parent[i] = i;
    }
    // find function to search for root of the cc
    ll find(ll u){
        if(parent[u] == u)return u;
        return parent[u] = find(parent[u]);
    }
    // merge two connected components
    bool unite(ll u, ll v){
        u = find(u);
        v = find(v);
        if(u == v)return false;
        if(sz[u] < sz[v])swap(u, v);
        sz[u] += sz[v];
        parent[v] = u;
        return true;
    }
};
// Struct for information of an edge
struct Edge{
    ll a, b, c;
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m; cin >> n >> m;
    // Kruskal + DSU to build MST ~ operating on sorted edge
    vector<Edge>edge;
    for(ll i = 1; i <= m; i++){
        ll a, b, c; cin >> a >> b >> c;
        a--; b--;
        edge.push_back({a, b, c});
    }
    // sort based on the cost
    sort(edge.begin(), edge.end(), [](const Edge &a, const Edge &b){
        return a.c < b.c;
    });
    DSU dsu(n);
    ll cost = 0; 
    ll num_edge = 0; // number of already processed edges
    for(auto [a, b, c] : edge){
        if(num_edge == n - 1) break; // n-1 successfully connected edges have been accepted -> n vertex has been connected now -> break
        if(dsu.unite(a, b)){
            num_edge++;
            cost += c; 
        }
    }
    if(num_edge != n - 1)cout << "IMPOSSIBLE"; // Graph is not connected -> the number of edge having been accepted is less than n - 1
    else cout << cost;
}

