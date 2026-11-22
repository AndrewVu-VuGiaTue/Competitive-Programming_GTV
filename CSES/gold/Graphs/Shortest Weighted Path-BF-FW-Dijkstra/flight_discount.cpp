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
 * Problem: Flight Discount
 * Platform: CSES Problem Set
 * Problem ID: 1195
 * Link: https://cses.fi/problemset/task/1195
 *
 * Topics:
 *   - Graph Theory
 *   - Single-Source Shortest Path (SSSP)
 *   - Dijkstra's Algorithm
 *   - State-Expanded Graph
 *   - Dynamic Programming on States
 *   - Min Heap / Priority Queue
 *   - Edge Relaxation
 *
 * Approach:
 *   1. Represent the directed weighted graph using
 *      an adjacency list: adj[u] = {v, weight}.
 *
 *   2. Expand each city into two states:
 *      - (u, 0): Discount has not been used.
 *      - (u, 1): Discount has already been used.
 *
 *   3. Define dp[u][used]:
 *      Minimum cost to reach city u with the
 *      corresponding discount state.
 *
 *   4. Initialize:
 *      dp[1][0] = 0
 *      dp[1][1] = INF
 *
 *   5. Run Dijkstra using a min-priority queue
 *      storing {city, used, cost}.
 *
 *   6. For every directed edge u -> v with weight w,
 *      consider the following transitions:
 *
 *      (A) Travel normally:
 *          dp[v][used] = min(
 *              dp[v][used],
 *              dp[u][used] + w
 *          );
 *
 *      (B) Use the discount (only if used == 0):
 *          dp[v][1] = min(
 *              dp[v][1],
 *              dp[u][0] + w / 2
 *          );
 *
 *   7. Skip outdated priority queue entries:
 *      if (cost != dp[u][used]) continue;
 *
 *   8. Stop when state (n, 1) is extracted,
 *      meaning the destination has been reached
 *      optimally with the discount used.
 *
 * Key Insights:
 *   - Dijkstra can operate on states rather than
 *     only on the original graph vertices.
 *
 *   - Each original vertex is expanded into two
 *     states representing the coupon status.
 *
 *   - The expanded graph has 2N vertices and
 *     at most 3M directed edges.
 *
 *   - All transition costs remain non-negative,
 *     so Dijkstra's greedy property still holds.
 *
 *   - The discount can only be applied once,
 *     since transitions from used = 1 back to
 *     used = 0 are not allowed.
 *
 * Base Case:
 *   dp[1][0] = 0
 *   All other states are initialized to INF.
 *
 * Answer:
 *   dp[N][1]
 *
 * Time Complexity:  O((N + M) * log(N + M))
 * Space Complexity: O(N + M)
 *
 * Key Pattern:
 *   Dijkstra + State Expansion + Binary State
 *   + Edge Relaxation + Lazy Deletion
 *
 * Generalization:
 *   Useful for shortest path problems involving:
 *   - One-time discounts or special operations.
 *   - Limited-use abilities or resources.
 *   - State-dependent movement costs.
 *   - Additional constraints on paths.
 */

// struct to denote all the information of a location
struct Location{
    ll pos; // current city
    bool used; // whether discount has been used or not
    ll cost; // cost to current city
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m; cin >> n >> m;
    vector<vector<pair<ll,ll>>> adj(n + 1);
    for(ll i = 1; i <= m; i++){
        ll a, b, c; cin >> a >> b >> c;
        adj[a].push_back({b, c}); // target city and cost
    }
    // dp[i][j] means the min cost to reach city i and j means the current state of coupon (has been used or not?)
    vector<array<ll, 2>> dp(n + 1, {INF, INF}); // all city is unreachable at the moment (except city 1) -> dist = INF
    
    // Dijkstra + dp
    auto larger = [](const Location &a, const Location &b){
        return a.cost > b.cost;
    }; // need a lambda function when using customized data structure with priority queue
    priority_queue<Location, vector<Location>, decltype(larger)>q(larger); // decltype to define comparator and pass "larger" to constructor
    
    q.push({1, false, 0}); // start from city 1
    dp[1][0] = 0; // cost from city 1 to 1 = 0. At city 1, there has not been any flights yet, so only dp[1][0] is initiated (discount could not be used)
    
    while(!q.empty()){
        auto [pos, used, cost] = q.top(); q.pop();
        if(dp[pos][used] != cost)continue; // already been processed with min cost at city pos with the state "used"
        if(pos == n && used)break; // the min cost to city n has already been reached

        for(auto [v , c] : adj[pos]){
            // 2 options: use discount at the moment if it has not been used or save it for later (~or choose normal path if it has already been used before)
            if(!used){ // use at the moment
                ll new_cost = cost + c / 2;
                if(new_cost < dp[v][1]){
                    dp[v][1] = new_cost;
                    q.push({v, true, new_cost});
                }
            }
            ll new_cost = cost + c;
            if(new_cost < dp[v][used]){ // save it for later, not use at the moment
                // or if the discount has already been used, we could only choose the normal path and update dp based on the state of "used"
                dp[v][used] = new_cost;
                q.push({v, used, new_cost});
            }
        }
    }
    cout << dp[n][1];

}
