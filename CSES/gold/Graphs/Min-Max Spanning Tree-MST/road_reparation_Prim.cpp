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
 *   - Prim's Algorithm (Lazy Implementation)
 *   - Greedy Algorithms
 *   - Cut Property
 *   - Priority Queue / Min Heap
 *   - Adjacency List
 *   - Graph Traversal
 *   - Connectivity
 *
 * Approach:
 *   1. Build an undirected weighted adjacency list.
 *   2. Start from vertex 1 with an initial cost of 0.
 *   3. Maintain a min heap storing pairs {edge_weight, vertex}.
 *   4. Repeatedly extract the minimum-weight candidate:
 *      - If the vertex is already visited, skip it.
 *      - Otherwise, include the vertex in the current tree
 *        and add the corresponding edge weight to the total cost.
 *      - Push all outgoing edges leading to unvisited vertices
 *        into the min heap.
 *   5. If all N vertices are visited, return the total cost.
 *      Otherwise, the graph is disconnected.
 *
 * Key Observations:
 *   - Prim maintains a single connected tree throughout
 *     the construction process.
 *   - Each successful iteration adds exactly one new vertex.
 *   - The visited and unvisited sets define a dynamic cut.
 *   - The minimum-weight edge crossing this cut is a safe
 *     greedy choice according to the Cut Property.
 *   - Visiting only unvisited vertices prevents cycles.
 *   - The starting vertex does not affect the optimal cost,
 *     although it may affect the structure of the resulting MST.
 *   - Lazy Prim allows multiple candidate edges for the same
 *     vertex and discards outdated candidates when popped.
 *
 * Prim vs. Dijkstra:
 *   - Dijkstra minimizes cumulative distance from the source.
 *   - Prim minimizes the weight of the edge connecting a new
 *     vertex to the current tree.
 *
 *   Dijkstra: dist[v] = min(dist[v], dist[u] + w(u, v))
 *   Prim:     key[v]  = min(key[v], w(u, v))
 *
 *   This implementation uses Lazy Prim without a key array.
 *
 * Prim vs. Kruskal:
 *   - Prim: Expand a single connected tree.
 *   - Kruskal: Merge multiple connected components.
 *   - Both rely on the Cut Property for greedy correctness.
 *
 * Correctness:
 *   At each iteration, the min heap provides the minimum-weight
 *   edge crossing the cut between visited and unvisited vertices.
 *   By the Cut Property, this edge is safe to include.
 *   Repeating this process preserves the invariant that the
 *   selected edges are a subset of some MST.
 *   Once all N vertices are accepted, the selected N - 1 edges
 *   form a Minimum Spanning Tree.
 *
 * Time Complexity: O(N + M log M)
 *   - Adjacency List Construction: O(N + M)
 *   - Graph Traversal: O(N + M)
 *   - Priority Queue Operations: O(M log M)
 *
 * Space Complexity: O(N + M)
 *   - Adjacency List: O(N + M)
 *   - Priority Queue: O(M)
 *   - Visited Array: O(N)
 *
 * Implementation: Lazy Prim + Min Heap
 * Language: C++17
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m; cin >> n >> m;
    // Prim ~ Operating quite the same as Dijkstra
    // dist[v] now means the min edge's weight to connect vertex v to current MST
    // Prim maintains one MST, usually starting from node 1
    vector<vector<pll>> adj(n + 1);
    for(ll i = 1; i <= m; i++){
        ll a, b, c; cin >> a >> b >> c;
        adj[a].push_back({b, c}); 
        adj[b].push_back({a, c}); // 2-way road
    }

    // Starting Prim
    vector<ll> dist(n + 1, INF); // Unreachable yet
    priority_queue<pll, vector<pll>, greater<pll>> pq;
    pq.push({0, 1}); // MST from vertex 1
    vector<bool> visited(n + 1, false); // to check whether the vertex is in the MST or not
    ll ans = 0;
    ll num = 0; // number of accepted vertices
    while(!pq.empty()){
        auto [cur_cost, u] = pq.top(); pq.pop();
        if(visited[u]) continue; // already contained in MST
        visited[u] = true;
        ans += cur_cost; // put this after the if to only update the smallest cost to merge vertex u into the current MST
        num++;
        for(auto [v, c] : adj[u]){
            if(!visited[v])pq.push({c, v});
        }
    }
    // As Prim acts on gready strategy with priority_queue(min heap) -> the min cost to merge the vertex u (current vertex) is always processed first
    if(num == n)cout << ans; // n accepted vertices -> There is at least 1 MST
    else cout << "IMPOSSIBLE";
}
