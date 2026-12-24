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
 * Problem: Photo Op
 * Contest: USACO 2025 January - Gold
 * Problem: 3
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=1475
 *
 * Topics:
 *   - Computational Geometry
 *   - Triangle Inequality
 *   - Line Segment Intersection
 *   - Greedy Optimization
 *   - Region Compression
 *   - Sorted Sets and Multiset
 *   - Dynamic Interval Maintenance
 *   - Cascade Merging
 *   - Custom Comparator (Lambda Expression)
 *   - Chronological Sweep
 *   - Sentinel Boundaries
 *   - Amortized Analysis
 *
 * Approach:
 *   Reduce the geometric shortest path problem to dynamic
 *   maintenance of valid regions between obstacles.
 *
 *   Represent intersecting obstacles as compressed Bad Regions
 *   and maintain the shortest path cost of every Good Region
 *   between consecutive Bad Regions.
 *
 * Key Observation 1: Shortest Path Decomposition
 *   By the triangle inequality, an optimal path can always
 *   be represented using at most three line segments:
 *
 *       (X, 0) -> (u, 0) -> (0, v) -> (0, Y)
 *
 *   Its total Euclidean distance is:
 *
 *       D(u, v) = |X - u| + sqrt(u^2 + v^2) + |Y - v|
 *
 *   Therefore, no explicit graph construction or shortest
 *   path algorithm such as Dijkstra is required.
 *
 * Key Observation 2: Geometric Intersection
 *   Consider a candidate diagonal path from (u, 0) to (0, v)
 *   and an obstacle from (x, 0) to (0, y).
 *
 *   For positive axis intercepts, the two segments properly
 *   cross if and only if:
 *
 *       (u - x) * (v - y) < 0
 *
 *   Consequently:
 *       - If u < x, then v <= y.
 *       - If u > x, then v >= y.
 *       - If u = x, no additional restriction is imposed.
 *
 *   Touching endpoints and coincident segments are permitted
 *   under the non-crossing condition.
 *
 *   For a fixed positive u, the feasible interval of v is:
 *
 *       L(u) = max(y[i] for all x[i] < u)
 *       R(u) = min(y[i] for all x[i] > u)
 *
 *   A direct diagonal crossing is feasible only when:
 *
 *       L(u) <= R(u)
 *
 * Key Observation 3: Optimal Endpoint Selection
 *   For a fixed u, consider:
 *
 *       f(v) = sqrt(u^2 + v^2) + |Y - v|
 *
 *   By the triangle inequality:
 *       - f(v) is non-increasing for v <= Y.
 *       - f(v) is increasing for v >= Y.
 *
 *   Therefore, the optimal feasible v is the point closest
 *   to Y inside its valid interval:
 *
 *       v = clamp(Y, L(u), R(u))
 *
 *   By symmetry, the same property applies to u.
 *
 *   Given a feasible region:
 *
 *       u in [xL, xR]
 *       v in [yL, yR]
 *
 *   The optimal endpoints are:
 *
 *       u = clamp(X, xL, xR)
 *       v = clamp(Y, yL, yR)
 *
 *   Thus, the optimal cost of a Good Region can be
 *   calculated in O(1).
 *
 * Key Observation 4: Bad Region Compression
 *   If two obstacles cross, the coordinates strictly between
 *   their endpoints cannot be used for a direct crossing
 *   between the positive X-axis and Y-axis.
 *
 *   Compress intersecting obstacles into a Bad Region:
 *
 *       Region = {x_min, x_max, y_min, y_max}
 *
 *   Every new obstacle initially forms a degenerate region:
 *
 *       {x, x, y, y}
 *
 *   Merging two Bad Regions only requires maintaining
 *   the minimum and maximum coordinates on both axes.
 *
 *       x_min = min(a.x_min, b.x_min)
 *       x_max = max(a.x_max, b.x_max)
 *       y_min = min(a.y_min, b.y_min)
 *       y_max = max(a.y_max, b.y_max)
 *
 * Key Observation 5: Region Merging Condition
 *   Assume region A precedes region B in increasing order
 *   of x_min.
 *
 *   They can remain independent if and only if:
 *
 *       A.x_max <= B.x_min
 *       A.y_max <= B.y_min
 *
 *   Otherwise, they must be merged:
 *
 *       A.x_max > B.x_min ||
 *       A.y_max > B.y_min
 *
 *   A newly merged region may conflict with additional
 *   neighboring regions, resulting in cascade merging.
 *
 * Key Observation 6: Good Regions
 *   Every pair of consecutive Bad Regions L and R defines
 *   a Good Region with feasible endpoint intervals:
 *
 *       u in [L.x_max, R.x_min]
 *       v in [L.y_max, R.y_min]
 *
 *   Its minimum floored distance is calculated as:
 *
 *       u = clamp(X, L.x_max, R.x_min)
 *       v = clamp(Y, L.y_max, R.y_min)
 *
 *       cost(L, R) = |X - u|
 *                  + integer_sqrt(u*u + v*v)
 *                  + |Y - v|
 *
 *   The global answer is the minimum cost among all
 *   currently existing Good Regions.
 *
 * Data Structures:
 *   1. set<Region, CustomComparator>:
 *      Maintains compressed Bad Regions ordered by x_min.
 *
 *   2. multiset<ll>:
 *      Maintains the minimum floored distance associated
 *      with every pair of consecutive Bad Regions.
 *
 *   The current answer can be retrieved in O(1):
 *
 *       *cost.begin()
 *
 * Dynamic Region Operations:
 *
 *   1. Insert a Bad Region M between L and R:
 *      - Remove cost(L, R).
 *      - Insert cost(L, M).
 *      - Insert cost(M, R).
 *      - Insert M into the ordered set.
 *
 *   2. Remove a Bad Region M between L and R:
 *      - Remove cost(L, M).
 *      - Remove cost(M, R).
 *      - Insert cost(L, R).
 *      - Erase M from the ordered set.
 *
 *   These operations maintain all unaffected Good Regions
 *   without recomputing their costs.
 *
 * Cascade Merging:
 *   For every new photo op (x, y):
 *
 *   1. Initialize cur = {x, x, y, y}.
 *   2. Find its insertion position using lower_bound(cur).
 *   3. Check the preceding and succeeding Bad Regions.
 *   4. If a conflicting neighbor exists:
 *      - Merge the neighbor into cur.
 *      - Erase the old neighbor and update its costs.
 *      - Recompute the insertion position.
 *   5. Repeat until no neighboring conflict remains.
 *   6. Insert the fully merged Bad Region.
 *
 * Chronological Query Processing:
 *   Photo ops are already given in non-decreasing order
 *   of their starting times.
 *
 *   Maintain a global pointer ptr and process all photo ops
 *   with starting time <= the current time.
 *
 *   Output the minimum cost after processing all photo ops
 *   belonging to the current time step.
 *
 * Sentinel Technique:
 *   Initialize two artificial Bad Regions:
 *
 *       {0, 0, 0, 0}
 *       {INF, INF, INF, INF}
 *
 *   They represent the outer boundaries and guarantee that
 *   every real region has a predecessor and a successor.
 *
 *   Initially, the only Good Region covers all relevant
 *   coordinates, giving:
 *
 *       floor(sqrt(X*X + Y*Y))
 *
 * Numerical Precision:
 *   Since the distances along both axes are integers:
 *
 *       floor(a + sqrt(b)) = a + floor(sqrt(b))
 *
 *   Store integer costs instead of floating-point distances.
 *
 *   Use integer_sqrt() with correction loops to guarantee:
 *
 *       r*r <= b < (r+1)*(r+1)
 *
 *   This prevents floating-point rounding errors near
 *   perfect squares.
 *
 * Important Implementation Details:
 *   - Sort regions by x_min using a custom comparator.
 *   - lower_bound(cur) directly identifies the right neighbor.
 *   - prev(lower_bound(cur)) identifies the left neighbor.
 *   - Recompute lower_bound() after every merge.
 *   - Never insert cur before all conflicts are resolved.
 *   - Use cost.erase(cost.find(value)) to remove exactly
 *     one occurrence of a potentially duplicated cost.
 *   - Retrieve the answer only after completing all merges.
 *   - Process all events at the same time before outputting.
 *   - Never remove sentinel regions.
 *
 * Invariants:
 *   - Bad Regions are ordered consistently on both axes.
 *   - No two consecutive stored Bad Regions require merging.
 *   - Every consecutive pair defines exactly one Good Region.
 *   - cost.size() = regions.size() - 1.
 *   - Every stored cost is the minimum floored distance
 *     through its corresponding Good Region.
 *   - The global shortest distance is non-decreasing over time.
 *
 * Amortized Analysis:
 *   Although one insertion may trigger multiple merges,
 *   each merge permanently removes one existing set entry.
 *
 *   Each photo op creates at most one new set entry.
 *   Therefore, the total number of region removals across
 *   the entire algorithm is O(N).
 *
 *   Each insertion, removal, and neighbor search requires
 *   O(log N) time.
 *
 * General Pattern:
 *   Geometric Reduction + Region Compression +
 *   Dynamic Interval Maintenance.
 *
 *   Reduce a continuous geometric optimization problem to
 *   a discrete collection of ordered regions, then maintain
 *   only the local changes caused by each new event.
 *
 * Related Problems:
 *   - CSES 1163: Traffic Lights
 *     (Dynamic Interval Splitting)
 *   - CSES 1188: Bit Inversions
 *     (Dynamic Interval Splitting and Merging)
 *   - USACO 2018 February Gold: Snow Boots
 *     (Monotonic Sweep and Amortized Interval Merging)
 *
 * Time Complexity: O(N log N + T)
 * Space Complexity: O(N)
 */


 
// Contain the information about a cow posing
struct Cow{
    ll s, x, y;
};
// Struct Region to contain the relevant information about a Region
struct Region{
    ll x_min, x_max, y_min, y_max;
};

// function to calculate the integer sqrt 
ll integer_sqrt(ll x){
    ll l = sqrt(x);

    while((l + 1) * (l + 1) <= x) l++;
    while(l * l > x) l--;
    return l;

}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, t; cin >> n >> t;
    ll X, Y; cin >> X >> Y;

    // Start from (X, 0) to (0, Y)
    // -> Decompose the shortest road based on the triangle inequality:
    // (X, 0) -> (u, 0) -> (0, v) -> (0, Y)
    // Distance: dist = |u - X| + sqrt(u^2 + v^2) + |Y - v|
    // * Crossing lines != Coincident lines -> Coincident lines are still valid
    auto distance = [&](ll u, ll v){
        return abs(u - X) + integer_sqrt(u * u + v * v) + abs(Y - v);
    };

    vector<Cow> cow(n);
    for(auto &c : cow) cin >> c.s >> c.x >> c.y;

    // For an u, there are 3 cases:
    // case 1: u < x -> v <= y
    // case 2: u > x -> v >= y
    // case 3: u = x -> no constraint
    // L(u) <= v <= R(u), with L(u) is the max of y bounded, and R(u) is the min of y bounded
    // if L(u) > R(u) -> there is no v satisfying
    // To minimize the cost, choosing v lying within the range L(u) and R(u) and closest to Y (triangle inequality)
    // Now there 3 cases for v and Y:
    // case 1: Y < L(u) (outside the range to left): v = L(u)
    // case 2: Y > R(u) (outside the range to right): v = R(u)
    // case 3: L(u) <= Y <= R(u) (inside the range): v = Y
    // -> v = min(R(u), max(Y, L(u))) -> clamp function: clamp(Y, L, R)

    // *Observation: For intersected lines, the range between their (x_min and x_max) and (y_min and y_max) cannot be used anymore
    // Check intersected lines with the inequality: (x1 - x2)(y1 - y2) < 0
    // Label the region in which x, y cannot be used is Bad Region
    // As there could be many Bad Regions, they could co-exist or be merged into a larger one:
    // case 1: region1.x_max < region2.min and region1.y_max < region2.y_min -> co-exist
    // case 2: violate just one aforementioned condition -> needing merging into a larger one
    // *** The problem guarantees: all x are distinct and all y are distinct -> no need to concern x1 = x2
    
    // check condition for merging
    auto check_merge = [](const Region &a, const Region &b){
        return a.x_max > b.x_min || a.y_max > b.y_min;
    };
    // merge into a bad region
    auto merge = [](const Region &a, const Region &b) -> Region{
        return {min(a.x_min, b.x_min), max(a.x_max, b.x_max), min(a.y_min, b.y_min), max(a.y_max, b.y_max)};
    };

    // a set to maintain all Bad Regions based on x_min
    // lambda expression for custom comparator
    auto cmp = [](const Region &a, const Region &b){
        return a.x_min < b.x_min;
    };
    set<Region, decltype(cmp)> regions(cmp);
    // Set up sentinel values
    regions.insert({0, 0, 0, 0});
    regions.insert({INF, INF, INF, INF});

    // The region between Bad Regions is a valid one
    // Supposing that L, R are 2 continuous Bad Regions
    // -> need to calculate the cost of the Middle Region
    auto get_cost = [&](const Region &L, const Region &R){
        ll u = clamp(X, L.x_max, R.x_min);
        ll v = clamp(Y, L.y_max, R.y_min);

        return distance(u, v);
    };

    // multiset to store cost
    multiset<ll> cost;
    cost.insert(get_cost(*regions.begin(), *regions.rbegin())); // time 0
   
    // insert a new Bad Region
    auto insert_region = [&](const Region &M){
        auto it = regions.lower_bound(M);

        Region L = *prev(it);
        Region R = *it;

        // Erase the old cost
        cost.erase(cost.find(get_cost(L, R)));

        // Insert new costs
        cost.insert(get_cost(L, M));
        cost.insert(get_cost(M, R));

        // Insert a new Bad Region
        regions.insert(M);
    };

    // remove a Bad Region
    auto erase_region = [&](auto it){
        Region L = *prev(it);
        Region M = *it;
        Region R = *next(it);

        // Remove the cost of the old region
        cost.erase(cost.find(get_cost(L, M)));
        cost.erase(cost.find(get_cost(M, R)));

        // Insert the new cost of the interval [L, R]
        cost.insert(get_cost(L, R));

        // Remove the Bad Region
        regions.erase(it);
    };

    // add a new cow
    auto add_cow = [&](ll x, ll y){
        Region cur = {x, x, y, y};

        // merge until cannot be merged anymore
        while(true){
            auto it = regions.lower_bound(cur);

            // case 1: merge with left region
            if(it != regions.begin()){
                auto left = prev(it);

                if(check_merge(*left, cur)){
                    cur = merge(*left, cur);
                    erase_region(left); // delete after merging
                    continue; // skip after merging as cur has been changed now
                }
            }

            // case 2: merge with right region
            if(it != regions.end()){
                auto right = it;

                if(check_merge(cur, *right)){
                    cur = merge(cur, *right);
                    erase_region(right); // delete after merging
                    continue;
                }
            }

            break; // no more regions needing merging
        }
        insert_region(cur); // insert cur after merging
    };

    // starting processing from 0 to n - 1
    // the problem guarantees the time in increasing order -> use a pointer to cover all cow having time <= T_cur
    ll ptr = 0;
    for(ll time = 0; time < t; time++){
        while(ptr < n && cow[ptr].s <= time){
            add_cow(cow[ptr].x, cow[ptr].y);
            ptr++;
        }
        cout << *cost.begin() << "\n";
    }

}

