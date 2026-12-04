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
 * Problem: Snow Boots
 * Contest: USACO 2018 February - Gold
 * Problem: 1
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=813
 *
 * Topics:
 *   - Offline Query Processing
 *   - Sorted Sets
 *   - Dynamic Interval Maintenance
 *   - Interval Merging
 *   - Monotonic Sweep
 *   - Monotonic Aggregate Maintenance
 *   - Two Pointers
 *   - Custom Comparator (Lambda Expression)
 *   - Sentinel Boundaries
 *
 * Approach:
 *   Process all boots offline in descending order of their
 *   maximum snow tolerance.
 *
 *   Maintain a sorted set of valid tile positions and a
 *   variable max_gap representing the maximum distance
 *   between two consecutive valid tiles.
 *
 * Key Observation 1: Reachability as Maximum Gap
 *   For a boot with snow tolerance s and maximum step d,
 *   Farmer John can only stand on tiles satisfying:
 *
 *       f[i] <= s
 *
 *   Let P = {p1, p2, ..., pk} be the sorted valid positions.
 *
 *   Reaching the destination is possible if and only if:
 *
 *       max(p[i + 1] - p[i]) <= d
 *
 *   Therefore, no explicit graph traversal or DP is needed.
 *
 * Key Observation 2: Offline Query Processing
 *   Let P(s) denote the set of valid positions for tolerance s.
 *
 *   If s1 >= s2, then:
 *
 *       P(s2) is a subset of P(s1).
 *
 *   By processing boots in descending order of tolerance,
 *   tiles only need to be removed and never reinserted.
 *
 *   Sort both boots and tiles in descending order of their
 *   snow tolerance and snow depth, respectively.
 *
 *   Maintain a global pointer ptr to process each invalid
 *   tile at most once throughout the entire algorithm.
 *
 * Key Observation 3: Interval Merging
 *   Removing a tile at position pos merges its two adjacent
 *   intervals.
 *
 *   Let l and r be the nearest remaining valid positions
 *   to the left and right of pos.
 *
 *   The original gaps are:
 *       pos - l
 *       r - pos
 *
 *   After removing pos, the new gap becomes:
 *
 *       (pos - l) + (r - pos) = r - l
 *
 * Key Observation 4: Monotonic Maximum Gap
 *   Since the algorithm only merges intervals:
 *
 *       r - l >= max(pos - l, r - pos)
 *
 *   Therefore, the maximum gap is monotonically
 *   non-decreasing throughout the entire sweep.
 *
 *   Unlike general dynamic interval maintenance problems,
 *   no multiset of interval lengths is required.
 *
 *   Simply update:
 *
 *       max_gap = max(max_gap, r - l)
 *
 * Key Observation 5: Natural Sentinel Boundaries
 *   The problem guarantees:
 *
 *       f[0] = f[N - 1] = 0
 *       s >= 0
 *
 *   Therefore, positions 0 and N - 1 are never removed
 *   from the sorted set.
 *
 *   Every removed tile must have both a valid predecessor
 *   and a valid successor.
 *
 *   Consequently, prev(it) and next(it) can be safely
 *   dereferenced without additional boundary checks.
 *
 * Algorithm:
 *   1. Store each tile as {snow_depth, original_position}.
 *   2. Store each boot as {tolerance, max_step, original_id}.
 *   3. Sort tiles by snow depth in descending order.
 *   4. Sort boots by snow tolerance in descending order.
 *   5. Initialize the sorted set with all tile positions.
 *   6. Initialize ptr = 0 and max_gap = 1.
 *
 *   7. For each boot (s, d, idx):
 *      While ptr < N and tile[ptr].first > s:
 *        - Retrieve the position of the invalid tile.
 *        - Find its iterator in the sorted set.
 *        - Obtain l = *prev(it) and r = *next(it).
 *        - Update max_gap = max(max_gap, r - l).
 *        - Remove the invalid tile.
 *        - Increment ptr.
 *
 *      Answer the current query:
 *          ans[idx] = (max_gap <= d)
 *
 *   8. Output answers in the original boot order.
 *
 * Important Implementation Details:
 *   - Remove tiles with depth strictly greater than s.
 *   - Preserve original boot indices before sorting.
 *   - Never reset ptr, dif, or max_gap between queries.
 *   - Retrieve neighboring positions before erasing it.
 *   - Each tile is removed at most once.
 *   - The maximum gap may increase or remain unchanged.
 *   - Output exactly B answers, not N answers.
 *
 * Invariants:
 *   - Positions 0 and N - 1 always remain in the set.
 *   - ptr is monotonically non-decreasing.
 *   - max_gap is monotonically non-decreasing.
 *   - After processing all removals for a boot, the set
 *     contains exactly the positions satisfying f[i] <= s.
 *   - max_gap equals the largest distance between two
 *     consecutive remaining positions.
 *
 * General Pattern:
 *   Offline Threshold Queries + Monotonic State Maintenance.
 *
 *   When queries differ by a threshold, sort them to create
 *   a monotonic sequence of states. Reuse the previous state
 *   instead of rebuilding the data structure for every query.
 *
 *   If the aggregate value is also monotonic, maintain it
 *   directly rather than storing all individual contributions.
 *
 * Alternative Approaches:
 *   - Offline Processing + Doubly Linked List
 *   - Offline Processing + Disjoint Set Union (DSU)
 *
 * Related Problems:
 *   - CSES 1163: Traffic Lights
 *     (Dynamic Interval Splitting)
 *   - CSES 1188: Bit Inversions
 *     (Dynamic Interval Splitting and Merging)
 *
 * Complexity Analysis:
 *   - Sorting tiles: O(N log N)
 *   - Sorting boots: O(B log B)
 *   - Sorted set initialization: O(N log N)
 *   - Total tile removals: O(N log N)
 *   - Answering all queries: O(B)
 *
 * Time Complexity: O(N log N + B log B)
 * Space Complexity: O(N + B)
 *
 * Verdict: Accepted
 */


 
// Struct Boot to contain information of boot i
struct Boot{
    ll s, d, idx;
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("snowboots.in", "r", stdin); freopen("snowboots.out", "w", stdout);
    ll n, b; cin >> n >> b;

    vector<pll> tile(n);
    for(ll i = 0; i < n; i++){
        cin >> tile[i].first;
        tile[i].second = i; // idx of tile[i]
    }

    vector<Boot> boot(b);
    for(ll i = 0; i < b; i++){
        ll s, d; cin >> s >> d;
        boot[i].s = s;
        boot[i].d = d;
        boot[i].idx = i;
    }

    // Observation 1: At boot i, FJ could only sit at tile[i] <= boot[i].s
    // Denote set of valid positions: P = {p1, p2, .., pk}
    // -> we only need to check for the maximum gap between two continuous valid positions to check the validity

    // Observation 2: Offline query processing
    // if boot[i].s > boot[j].s -> the set of valid positions for j is always <= that of i
    // -> boot tolerating worse has less valid positions
    // sort boots with s descending + sort tiles with f descending
    // -> move to a new boot that has worse s[i] -> only need to remove f > s_cur

    // Observation 3: Removal of a tile means merging interval
    // Remove a break point in dif -> merge two intervals
    
    // Observation 4: maximum gap is always monotonically non-decreasing as we move to smaller boots -> don't need a multiset to maintain maximum interval length

    // Offline query processing
    sort(boot.begin(), boot.end(), [](const Boot &a, const Boot &b){
        return a.s > b.s;
    });
    sort(tile.begin(), tile.end(), [](pll &a, pll &b){
        return a.first > b.first;
    });

    // Initiate all valid positions initially (break points)
    set<ll> dif;
    for(ll i = 0; i < n; i++) dif.insert(i);

    vector<bool> ans(b, false);
    ll max_gap = 1;
    ll ptr = 0;
    for(auto [s, d, idx] : boot){
        while(ptr < n && tile[ptr].first > s){
            ll pos = tile[ptr].second; // a break point
            auto it = dif.find(pos);

            ll l = *prev(it);
            ll r = *next(it);
            max_gap = max(max_gap, r - l);
            
            dif.erase(it);
            ptr++;
        }
        ans[idx] = (max_gap <= d);
    }
    for(ll i = 0; i < b; i++) cout << ans[i] << "\n";
}