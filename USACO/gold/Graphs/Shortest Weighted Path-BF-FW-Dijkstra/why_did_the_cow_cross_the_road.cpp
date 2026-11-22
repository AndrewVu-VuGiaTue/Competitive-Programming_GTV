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
 * Problem: Why Did the Cow Cross the Road
 * Contest: USACO 2017 February - Gold
 * Problem 1
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=717
 *
 * Topics:
 *   - Graph Theory
 *   - Dijkstra's Algorithm
 *   - Shortest Path on Grids
 *   - Graph Compression
 *   - Implicit Graph / On-the-Fly Edge Generation
 *   - Min Heap / Priority Queue
 *   - Manhattan Distance
 *
 * Approach:
 *   1. Model the N x N grid as a weighted graph.
 *      Moving to an adjacent cell costs T.
 *      After every 3 moves, Bessie must also pay
 *      the grass-eating cost of the current cell.
 *
 *   2. Compress every 3 consecutive moves into
 *      a single weighted edge.
 *
 *      Only the endpoint matters because the
 *      intermediate cells have no grass cost.
 *
 *   3. After exactly 3 moves, a valid endpoint
 *      must have Manhattan distance either:
 *
 *      (A) Distance = 3:
 *          (+/-3, 0), (0, +/-3),
 *          (+/-2, +/-1), (+/-1, +/-2)
 *          -> 12 possible positions.
 *
 *      (B) Distance = 1:
 *          (+/-1, 0), (0, +/-1)
 *          -> 4 possible positions.
 *
 *      Total: 16 possible transitions per cell.
 *
 *   4. Define dist[x][y]:
 *      Minimum time to reach cell (x, y)
 *      immediately after completing a group
 *      of 3 moves and eating grass.
 *
 *      The starting cell is a special initial
 *      state with dist[0][0] = 0.
 *
 *   5. Run Dijkstra using a min-priority queue
 *      storing {x, y, current_cost}.
 *
 *   6. For every valid 3-step transition:
 *
 *      new_cost = cur_cost + 3*T + grass[nx][ny]
 *
 *      dist[nx][ny] = min(
 *          dist[nx][ny],
 *          new_cost
 *      );
 *
 *   7. Handle terminal cases separately:
 *      Bessie may reach the destination with
 *      fewer than 3 moves remaining.
 *
 *      remaining = abs(N-1-x) + abs(N-1-y)
 *
 *      If remaining < 3:
 *          ans = min(
 *              ans,
 *              cur_cost + remaining*T
 *          );
 *
 *      If remaining == 3, the normal compressed
 *      transition must include grass cost.
 *
 *   8. Output the minimum total time.
 *
 * Key Insights:
 *   - Grass cost is only incurred after every
 *     third move, not after every single move.
 *
 *   - Compressing 3 moves removes the need to
 *     explicitly store steps % 3 as a DP state.
 *
 *   - Exactly 3 moves can result in Manhattan
 *     distance 1 or 3, not only distance 3.
 *
 *   - The 4 distance-1 transitions are important
 *     because backtracking may lead to a cheaper
 *     grass-eating location.
 *
 *   - The destination may be reached before
 *     completing another group of 3 moves.
 *     These terminal cases must be handled.
 *
 *   - All edge weights are non-negative, so
 *     Dijkstra's greedy property remains valid.
 *
 * State Space:
 *   - N*N grid cells.
 *   - At most 16 transitions per cell.
 *   - Edges are generated during Dijkstra.
 *
 * Base Case:
 *   dist[0][0] = 0
 *   All other distances = INF.
 *
 * Answer:
 *   Minimum total time to reach (N-1, N-1).
 *
 * Time Complexity:  O(N^2 * log N)
 * Space Complexity: O(N^2)
 *
 * Key Pattern:
 *   Grid Shortest Path + Graph Compression
 *   + Dijkstra + Implicit Edges + Terminal Cases
 *
 * Alternative Approach:
 *   State-Expanded Dijkstra with:
 *
 *   dist[x][y][steps % 3]
 *
 *   Each move costs T, and grass cost is added
 *   whenever the new step count is divisible by 3.
 *
 *   This alternative uses 3*N*N states.
 */

// State to denote the coordinates x, y and the current cost
struct State{
    ll x, y;
    ll cost;
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("visitfj.in", "r", stdin); freopen("visitfj.out", "w", stdout);
    ll n, T; cin >> n >> T;
    vector<vector<ll>> cost(n, vector<ll>(n , 0));
    for(ll i = 0; i < n; i++){
        for(ll j = 0; j < n; j++)cin >> cost[i][j];
    }
    // Only move N, S, E, W -> Manhattan Distance
    // With 3 moves from (i, j) -> there are 2 scenario for Manhattan Distance
    // 1st: 12 cases with (+-1, +-2), (+-2, +-1) and (+-3, 0), (0, +-3)
    // 2nd: 4 cases with (+-1, 0) and (0, +-1). This happend as, for example, Bessie could move from i, j -> i + 1, j -> i + 2, j -> i + 1, j
    // The 2nd case is important as, in certain cases, optimal way could be moving from i, j to i + 1, j to get grass at i + 1, j

    // (i, j) connects to (i_next, j_next) only when they satisfied the Manhattan Distance d = 1 or d = 3
    // -> enumerate this connection in Dijkstra Loop

    vector<vector<ll>>dist(n, vector<ll>(n, INF)); // Unreachable yet
    dist[0][0] = 0; // initial case

    // Custom comparator when using own Data Structure for priority queue
    auto larger = [](const State &a, const State &b){
        return a.cost > b.cost;
    };
    priority_queue<State, vector<State>, decltype(larger)>q(larger);

    // Dijkstra
    ll ans = INF;
    q.push({0, 0, 0});
    while(!q.empty()){
        auto [x, y, cur_cost] = q.top(); q.pop();
        if(dist[x][y] != cur_cost)continue; // min cost to (x, y) has been reached -> skip
        // Handling edge case if it only takes 0, 1 or 2 step(s) to reach the destination
        ll remaining = abs(n - 1 - x) + abs(n - 1 - y);
        if(remaining < 3)ans = min(ans, cur_cost + remaining * T);

        for(ll dx = -3; dx <= 3; dx++){
            for(ll dy = -3; dy <= 3; dy++){
                ll d = abs(dx) + abs(dy); // Current Manhattan Distance
                if(d != 3 && d != 1)continue; // invalid
                ll nx = x + dx;
                ll ny = y + dy;
                if(nx < 0 || nx >= n || ny < 0 || ny >= n)continue;
                ll new_cost = cur_cost + 3 * T + cost[nx][ny];
                if(new_cost < dist[nx][ny]){
                    dist[nx][ny] = new_cost;
                    q.push({nx, ny, new_cost});
                }
            }
        }
    }
    cout << ans;
}
