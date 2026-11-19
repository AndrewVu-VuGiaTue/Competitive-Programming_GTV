#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 998244353;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
/*
 * Problem: Shortest Routes I
 * Platform: CSES Problem Set
 * Problem ID: 1671
 * Link: https://cses.fi/problemset/task/1671
 *
 * Topics:
 *   - Graph Theory
 *   - Single-Source Shortest Path (SSSP)
 *   - Dijkstra's Algorithm
 *   - Greedy Algorithm
 *   - Min Heap / Priority Queue
 *   - Edge Relaxation
 *
 * Approach:
 *   1. Represent the directed weighted graph using
 *      an adjacency list: adj[u] = {v, weight}.
 *
 *   2. Initialize dist[1] = 0 and all other
 *      distances to INF.
 *
 *   3. Use a min-priority queue storing {distance, node}
 *      to process the node with the smallest tentative
 *      distance first.
 *
 *   4. For each extracted node u:
 *      - Skip outdated entries if d != dist[u].
 *      - Relax every outgoing edge (u, v, w):
 *          if dist[u] + w < dist[v]:
 *              dist[v] = dist[u] + w
 *              Push {dist[v], v} into the heap.
 *
 *   5. Output the shortest distances from node 1
 *      to all nodes.
 *
 * Key Insight:
 *   Since all edge weights are non-negative, when
 *   a node is extracted with its minimum valid
 *   distance, that distance is globally optimal.
 *
 *   Outdated heap entries can be ignored because
 *   a shorter path to the same node was already found.
 *
 * Time Complexity:  O((N + M) * log(N + M))
 * Space Complexity: O(N + M)
 *
 * Key Pattern:
 *   Weighted Graph + Greedy + Min Heap
 *   + Edge Relaxation + Lazy Deletion
 */
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m; cin >> n >> m;
    // Constraint: 10^5 -> Dijkstra (N + M)log N
    vector<vector<pair<ll,ll>>>adj(n + 1); // 
    for(ll i = 1; i <= m; i++){
        ll a, b, c; cin >> a >> b >> c;
        adj[a].emplace_back(b, c); // next node + weight
    }
    priority_queue<pair<ll,ll>, vector<pair<ll,ll>>, greater<pair<ll,ll>>> pq;
    vector<ll>dist(n + 1, INF); // Currently unreachable node = INF from node 1
    dist[1] = 0; // distance from node 1
    pq.push({dist[1], 1}); 
    while(!pq.empty()){
        auto[d, u] = pq.top(); pq.pop();
        if(d != dist[u])continue; // outdated distance -> skip -> avoiding TLE
        for(auto [v, dis] : adj[u]){
            if(dist[u] + dis < dist[v]){
                dist[v] = dist[u] + dis;
                pq.push({dist[v], v});
            }
        }
    } 
    for(ll i = 1; i <= n; i++)cout << dist[i] << " ";
}
