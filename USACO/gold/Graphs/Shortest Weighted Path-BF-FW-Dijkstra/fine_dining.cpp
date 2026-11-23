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
const ll six = 1e6;
/*
 * Problem: Fine Dining
 * Contest: USACO 2018 December - Gold
 * Problem 1
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=861
 *
 * Topics:
 *   - Graph Theory
 *   - Dijkstra's Algorithm
 *   - Multi-Source Dijkstra
 *   - Shortest Path Optimization
 *   - Initial Distance Offset
 *   - Edge Relaxation
 *   - Min Heap / Priority Queue
 *
 * Approach:
 *   1. Represent the undirected weighted graph
 *      using an adjacency list.
 *
 *   2. Run Dijkstra from barn N:
 *
 *      dist[u] = shortest distance from u to N.
 *
 *   3. For a cow starting at pasture s and
 *      visiting a haybale at pasture h:
 *
 *      Total travel time:
 *        dist(s, h) + dist[h]
 *
 *      Additional travel time:
 *        dist(s, h) + dist[h] - dist[s]
 *
 *      The route is acceptable if:
 *        dist(s, h) + dist[h] - dist[s] <= yummy[h]
 *
 *   4. Rearrange the inequality:
 *
 *      dist(s, h) + dist[h] - yummy[h] <= dist[s]
 *
 *      Define:
 *
 *      best[s] = min over all haybales h of:
 *                dist(s, h) + dist[h] - yummy[h]
 *
 *   5. Apply Multi-Source Dijkstra:
 *
 *      Initialize each pasture h containing
 *      a haybale with:
 *
 *        best[h] = dist[h] - yummy[h]
 *
 *      Push {best[h], h} into the min heap.
 *
 *      Run Dijkstra from all haybale sources
 *      simultaneously.
 *
 *   6. For every edge u -> v with cost w:
 *
 *      best[v] = min(best[v], best[u] + w)
 *
 *   7. For each pasture u from 1 to N-1:
 *
 *      Output 1 if best[u] <= dist[u].
 *      Otherwise, output 0.
 *
 * Key Insights:
 *   - The haybale does not reduce actual
 *     travel time. Its yumminess determines
 *     the maximum acceptable extra time.
 *
 *   - A cow may visit the barn before eating
 *     a haybale and then return to the barn.
 *
 *   - If a haybale lies on a shortest path,
 *     the additional travel time is zero.
 *
 *   - Multi-Source Dijkstra avoids running
 *     shortest path separately for each haybale.
 *
 *   - Sources can have different initial
 *     distances, including negative values,
 *     as long as edge weights are non-negative.
 *
 *   - If multiple haybales exist at the same
 *     pasture, keep the maximum yumminess.
 *
 * Base Cases:
 *   dist[N] = 0
 *   best[h] = dist[h] - yummy[h]
 *
 * Answer:
 *   best[u] <= dist[u] for each u = 1...N-1.
 *
 * Time Complexity:
 *   O((N + M) * log(N + M))
 *
 * Space Complexity:
 *   O(N + M)
 *
 * Key Pattern:
 *   Dijkstra + Multi-Source Dijkstra
 *   + Initial Distance Offset
 *   + Shortest Path Inequality Transformation
 *
 * Generalization:
 *   Useful for shortest path problems involving:
 *   - Multiple sources with different initial costs.
 *   - Rewards or benefits associated with vertices.
 *   - Comparing constrained routes against
 *     original shortest paths.
 *   - Shortest path with adjusted source costs.
 */
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("dining.in", "r", stdin); freopen("dining.out", "w", stdout);
    ll n, m, k; cin >> n >> m >> k;
    vector<vector<pair<ll,ll>>> adj(n + 1);
    for(ll i = 1; i <= m; i++){
        ll a, b, t; cin >> a >> b >> t;
        adj[a].push_back({b, t});
        adj[b].push_back({a, t});
    }
    vector<ll> yummy(n + 1, -INF);
    for(ll i = 1; i <= k; i++){
        ll idx, val; cin >> idx >> val;
        yummy[idx] = max(val, yummy[idx]); // yummy value at pasture idx
        // As multiple haybales can reside on a pasture -> keep the highest for greedy solving after
    }

    // Problem statement confusion clarification:
    // Suppose that dist[u] is the shortest path from u to N (barn), there are two options for eating haybales
    // 1st: haybale is right on the shortest path -> the time added to the original path (shortest path) is 0 
    // 2nd: haybale is not on the shortest path -> the time added to the original path (shortest path) must be <= yummy[h], where h is the pasture having a haybale
    // -> General Formula: dist(s, h) + dist[h] - dist[s] <= yummy[h]
    // where dist(s, h) is the shortest distance from s -> h
    // dist[h] is the shortest path from h to N, dist[s] is the shortest path from s to N
    
    vector<ll> dist(n + 1, INF); // Unreachable yet, shortest distance from u -> n
    dist[n] = 0;
    
    // Dijkstra to initiate dist[u] first
    priority_queue<pair<ll,ll>, vector<pair<ll,ll>>, greater<pair<ll,ll>>>q;
    q.push({0, n});
    while(!q.empty()){
        auto [cost, u] = q.top(); q.pop();
        if(cost != dist[u])continue; // skip outdated value
        for(auto [v, c] : adj[u]){
            ll new_cost = cost + c;
            if(new_cost < dist[v]){
                dist[v] = new_cost;
                q.push({new_cost, v});
            }
        }
    }

    // As there are multiple haybales available, we could use multi-source Dijkstra to calculate the dist(s, h) fast
    // Transform the formula: dist(s, h) + dist[h] - yummy[h] <= dist[s]
    // Move all h-related variable into one side for multi-source Dijkstra from the source h (having a haybale)
    vector<ll> best(n + 1, INF); // shortest time to get a haybale from u
    priority_queue<pair<ll,ll>, vector<pair<ll,ll>>, greater<pair<ll,ll>>>pq;
    for(ll i = 1; i <= n; i++){
        if(yummy[i] != INF){
            best[i] = dist[i] - yummy[i]; // at source, there is already a haybale -> added time = 0
            pq.push({best[i], i});  // cost first, node second
        }
    }    
    // Multi-source BFS finds h (having a haybale) that is nearest to u to minimize the left side of "transformed formula"
    while(!pq.empty()){
        auto [cost, u] = pq.top(); pq.pop();
        if(best[u] != cost)continue; // skip outdated value
        for(auto[v, c] : adj[u]){
            ll new_cost = cost + c;
            if(new_cost < best[v]){
                best[v] = new_cost;
                pq.push({new_cost, v});
            }
        } 
    }
    for(ll i = 1; i <= n - 1; i++){
        if(best[i] <= dist[i])cout << 1 << "\n";
        else cout << 0 << "\n";
    }
}
