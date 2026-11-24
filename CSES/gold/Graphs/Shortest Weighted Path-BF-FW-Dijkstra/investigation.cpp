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
 * Problem: Investigation
 * Platform: CSES Problem Set
 * Problem ID: 1202
 * Link: https://cses.fi/problemset/task/1202
 *
 * Topics:
 *   - Graph Theory
 *   - Dijkstra's Algorithm
 *   - Dynamic Programming on Shortest Paths
 *   - Shortest Path Counting
 *   - Min / Max Number of Edges
 *   - DAG DP / Topological Ordering
 *   - Min Heap / Priority Queue
 *   - Edge Relaxation
 *
 * Approach:
 *   1. Represent the directed weighted graph
 *      using an adjacency list.
 *
 *   2. Run Dijkstra from node 1 while maintaining
 *      four arrays for each node u:
 *
 *      dist[u]: Minimum cost to reach u.
 *      ways[u]: Number of shortest paths to u.
 *      mn[u]: Minimum flights among shortest paths.
 *      mx[u]: Maximum flights among shortest paths.
 *
 *   3. Initialize:
 *
 *      dist[1] = 0
 *      ways[1] = 1
 *      mn[1] = 0
 *      mx[1] = 0
 *
 *      All other distances and mn values = INF.
 *      All other ways and mx values = 0.
 *
 *   4. For each edge u -> v with weight w:
 *
 *      new_cost = dist[u] + w
 *
 *      Case A: new_cost < dist[v]
 *      A strictly shorter path has been found.
 *
 *        dist[v] = new_cost
 *        ways[v] = ways[u]
 *        mn[v] = mn[u] + 1
 *        mx[v] = mx[u] + 1
 *
 *        Push {dist[v], v} into the min heap.
 *
 *      Case B: new_cost == dist[v]
 *      Another shortest path has been found.
 *
 *        ways[v] = (ways[v] + ways[u]) % MOD
 *        mn[v] = min(mn[v], mn[u] + 1)
 *        mx[v] = max(mx[v], mx[u] + 1)
 *
 *   5. Skip outdated priority queue entries:
 *
 *      if (cost != dist[u]) continue;
 *
 *   6. Output:
 *
 *      dist[N] ways[N] mn[N] mx[N]
 *
 * Key Insights:
 *   - Dijkstra can maintain additional DP states
 *     while computing shortest distances.
 *
 *   - A strictly shorter path invalidates all
 *     previously recorded paths to that node.
 *     Therefore, overwrite all DP states.
 *
 *   - An equal-cost path contributes additional
 *     shortest routes without changing dist[v].
 *
 *   - Since all edge weights are strictly
 *     positive, every shortest-path edge
 *     u -> v satisfies dist[u] < dist[v].
 *
 *   - Therefore, all shortest-path predecessors
 *     of v are processed before v is extracted
 *     from the priority queue.
 *
 *   - Shortest-path edges form a DAG ordered
 *     by increasing distance.
 *
 *   - Dijkstra's extraction order acts like
 *     a topological order for the shortest-path DAG.
 *
 * Base Cases:
 *   dist[1] = 0
 *   ways[1] = 1
 *   mn[1] = mx[1] = 0
 *
 * Modulo:
 *   MOD = 1e9 + 7
 *
 * Answer:
 *   dist[N], ways[N], mn[N], mx[N]
 *
 * Time Complexity:
 *   O((N + M) * log(N + M))
 *
 * Space Complexity:
 *   O(N + M)
 *
 * Key Pattern:
 *   Dijkstra + DP on Shortest Paths
 *   + Path Counting + Min/Max Edge Counting
 *
 * Generalization:
 *   Useful for shortest-path problems involving:
 *   - Counting the number of optimal routes.
 *   - Finding the minimum/maximum number of edges
 *     among all shortest paths.
 *   - Maintaining additional information during
 *     shortest-path relaxation.
 *   - Combining Dijkstra with DAG DP.
 *
 * Important:
 *   The direct DP propagation relies on strictly
 *   positive edge weights. Zero-weight edges
 *   require additional consideration.
 */
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m; cin >> n >> m;
    vector<vector<pll>> adj(n + 1);
    for(ll i = 1; i <= m; i++){
        ll a, b, c; cin >> a >> b >> c;
        adj[a].push_back({b, c}); // 1-way flight
    }
    // dist to store the min_cost of the routes ~ question 1
    vector<ll> dist(n + 1, INF); // Unreachable yet
    dist[1] = 0;

    // ways to denote diffent ways to reach a node
    vector<ll> ways(n + 1, 0);
    ways[1] = 1; // Already at node 1 -> there is always one way

    // mn to denote the min number of flights needed
    // mx to denote the max number of flights needed
    vector<ll> mn(n + 1, INF); mn[1] = 0; // at city 1, we haven't had any flights yet
    vector<ll> mx(n + 1, 0); mx[1] = 0; // same as min

    // Important observation: c >= 1 -> if we go from u to v on shortest path
    // dist[u] < dist[v] -> this condition makes sure that all the dp state of u has been reached before the dp state of v
    // -> at the time we update different dp states for node v, all of the previous dp states needed have been processed

    // Dijkstra
    priority_queue<pll, vector<pll>, greater<pll>>pq;
    pq.push({0, 1});
    while(!pq.empty()){
        auto [cur_cost, u] = pq.top(); pq.pop();
        if(dist[u] != cur_cost)continue;
        for(auto [v, c] : adj[u]){
            ll next_cost = cur_cost + c;
            if(next_cost == dist[v]){ // there is another shortest path
                // v has already been reached at least from 1 another shortest path before this current shortest path from u to v
                ways[v] = (ways[u] + ways[v]) % MOD; // ways to reach u (current) + ways to reach v (previous)
                mn[v] = min(mn[v], mn[u] + 1); // one more flight
                mx[v] = max(mx[v], mx[u] + 1); // one more flight
            }
            else if(next_cost < dist[v]){ // the current path is the first shortest path
                ways[v] = ways[u] % MOD; // all the ways to reach v before must be overwritten by the ways to reach u (all the old paths to v is not valid now)
                mn[v] = mn[u] + 1; // all the number of flights to v before must also be replaced by the numbers of flights to u
                mx[v] = mx[u] + 1;
                dist[v] = next_cost;
                pq.push({next_cost, v});
            }
        }
    }
    cout << dist[n] << " " << ways[n] << " " << mn[n] << " " << mx[n]; 
    // Important note: As all the predecessors on shortest path has dist < dist[cur],
    // they has been processed before cur + an edge is 1-way path (in this problem)
    // DAG DP (Directed Acyclic Graph DP) -> a relevant topic in topo sort (DAG in which all vertices have been visited before its children)
}

