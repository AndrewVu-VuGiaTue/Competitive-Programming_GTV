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
 * Problem: Milk Pumping
 * Contest: USACO 2019 December - Gold
 * Problem 1
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=969
 *
 * Topics:
 *   - Graph Theory
 *   - Dijkstra's Algorithm
 *   - State-Expanded Graph
 *   - Dynamic Programming on States
 *   - Min Heap / Priority Queue
 *   - Bottleneck Path
 *   - Ratio Optimization
 *   - Edge Relaxation
 *
 * Approach:
 *   1. Represent the undirected weighted graph using
 *      an adjacency list: adj[u] = {v, cost, flow}.
 *
 *   2. Expand each junction into multiple states
 *      based on the bottleneck flow of the path.
 *
 *   3. Define dp[u][f]:
 *      Minimum total cost to reach junction u
 *      with bottleneck flow exactly f.
 *
 *   4. Initialize:
 *      dp[1][1000] = 0
 *      All other states = INF.
 *
 *      Since all edge flow rates are <= 1000,
 *      starting with flow = 1000 ensures that
 *      the first edge determines the initial flow.
 *
 *   5. Run Dijkstra using a min-priority queue
 *      storing {junction, cost, flow}.
 *
 *   6. For every edge u -> v with cost c and flow f_e,
 *      perform the following transition:
 *
 *      new_flow = min(current_flow, f_e)
 *      new_cost = current_cost + c
 *
 *      dp[v][new_flow] = min(
 *          dp[v][new_flow],
 *          dp[u][current_flow] + c
 *      );
 *
 *   7. Skip outdated priority queue entries:
 *      if (cost != dp[u][flow]) continue;
 *
 *   8. After Dijkstra, enumerate all possible
 *      bottleneck flow rates from 1 to 1000.
 *
 *      Answer = max(
 *          1000000 * flow / dp[N][flow]
 *      );
 *
 *      Use integer arithmetic to avoid
 *      floating-point precision errors.
 *
 * Key Insights:
 *   - The flow rate of a path is determined by
 *     its minimum-flow edge (bottleneck).
 *
 *   - Minimizing cost alone is insufficient,
 *     because the objective is to maximize
 *     the ratio flow / cost.
 *
 *   - By treating (junction, flow) as a state,
 *     we can minimize cost independently for
 *     each possible bottleneck flow.
 *
 *   - For the same (junction, flow), a path with
 *     higher cost is always dominated by a path
 *     with lower cost.
 *
 *   - All edge costs are positive, so Dijkstra
 *     remains valid on the expanded graph.
 *
 * State Space:
 *   - Original graph: N vertices, M edges.
 *   - Expanded graph: O(N * F) states.
 *   - Expanded transitions: O(M * F).
 *   - F = 1000 (maximum possible flow rate).
 *
 * Base Case:
 *   dp[1][1000] = 0
 *   All other dp states = INF.
 *
 * Answer:
 *   max(1000000LL * f / dp[N][f])
 *   for all reachable flow states f.
 *
 * Time Complexity:
 *   O(F * (N + M) * log(F * (N + M)))
 *
 * Space Complexity:
 *   O(N * F + M * F) worst case, including
 *   the priority queue's stored entries.
 *
 * Key Pattern:
 *   Dijkstra + State Expansion + Bottleneck Flow
 *   + Min-Cost DP + Ratio Optimization
 *
 * Generalization:
 *   Useful for shortest-path problems involving:
 *   - Path bottleneck constraints.
 *   - Minimizing cost independently for each resource level.
 *   - Maximizing a ratio of path properties.
 *   - Multi-dimensional shortest-path states.
 */

struct State{
    ll pos; // current junction
    ll cost; // current cost
    ll flow; // current flow 
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("pump.in", "r", stdin); freopen("pump.out", "w", stdout);
    ll n, m; cin >> n >> m;
    vector<vector<array<ll, 3>>> adj(n + 1);
    for(ll i = 1; i <= m; i++){
        ll a, b, c, f; cin >> a >> b >> c >> f;
        adj[a].push_back({b, c, f});
        adj[b].push_back({a, c, f}); // bi - directional
    }
    // dp[i][j] means the min cost to reach junction i at the flow rate of the path (j)
    vector<vector<ll>> dp(n + 1, vector<ll>(1001, INF)); // unreachable yet

    // dp[v][min(f_cur, f_next)] = min(dp[v][min(f_cur, f_next)], dp[u][f_cur] + cost)
    // v is the next junction | u is the current junction | cost from u -> v
    dp[1][1000] = 0; // as all flow rate <= 1000, when we take min(f_next, 1000) = f_next -> not reducing any flow rate of any path
    // if dp[1][0] = 0 -> all path would have flow = 0 -> wrong result

    // custom comparator when using priority queue with custom data structure
    auto larger = [](const State &a, const State &b){
        return a.cost > b.cost;
    };
    priority_queue<State, vector<State>, decltype(larger)>q(larger);
    q.push({1, 0, 1000}); 
    while(!q.empty()){
        auto u = q.top(); q.pop();
        if(dp[u.pos][u.flow] != u.cost)continue; // min state has already been reached
        for(auto [v, c, f] : adj[u.pos]){
            ll flow = min(u.flow, f);
            ll cost = c + u.cost; // next_cost + cur_cost
            if(cost < dp[v][flow]){
                dp[v][flow] = cost;
                q.push({v, cost, flow});
            }
        }
    }
    ll ans = 0;
    for(ll i = 1; i <= 1000; i++){
        if(dp[n][i] == INF)continue; // this state cannot be reached -> skip
        ans = max(ans, six * i / dp[n][i]);
    }
    cout << ans;
}
