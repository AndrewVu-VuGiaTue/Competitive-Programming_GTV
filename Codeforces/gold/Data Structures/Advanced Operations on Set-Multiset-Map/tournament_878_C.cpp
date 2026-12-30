#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 998244353;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
using pll = pair<ll,ll>;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
const ll MAX_SZ = 2e5 + 5;
/*
 * Problem: Tournament
 * Problem ID: Codeforces 878C
 * Contest: Codeforces Round 443 (Div. 1)
 * Problem: C
 * Difficulty: 2700
 * Link: https://codeforces.com/contest/878/problem/C
 *
 * Topics:
 *   - Graph Theory
 *   - Strongly Connected Components (SCC)
 *   - SCC Condensation Graph
 *   - Transitive Reachability
 *   - Multidimensional Dominance
 *   - Component Compression
 *   - Sorted Sets
 *   - Dynamic Interval Maintenance
 *   - Cascade Merging
 *   - Online Query Processing
 *   - Custom Comparator (Lambda Expression)
 *   - Amortized Analysis
 *
 * Approach:
 *   Transform the tournament into a directed graph and
 *   maintain its strongly connected components online
 *   without explicitly constructing the graph.
 *
 *   Represent every SCC using its minimum and maximum
 *   strength in each of the K sports, together with
 *   the number of players belonging to that SCC.
 *
 *   Maintain the SCCs in an ordered set and perform
 *   cascade merging whenever a new player violates
 *   the existing multidimensional dominance ordering.
 *
 * Key Observation 1: Graph Representation
 *   Define a directed edge u -> v if player u can defeat
 *   player v in at least one sport:
 *
 *       exists j such that strength[u][j] > strength[v][j]
 *
 *   A player can become the tournament champion if and
 *   only if that player can reach every other player
 *   in the directed graph.
 *
 *   Necessity:
 *       Every eliminated player loses to another player.
 *       Following the chain of eliminations backwards
 *       from the champion gives directed paths from the
 *       champion to all eliminated players.
 *
 *   Sufficiency:
 *       If a player can reach every other player, construct
 *       a directed spanning tree rooted at that player.
 *
 *       Process the tree from the leaves towards the root,
 *       allowing each parent to eliminate its children
 *       after they have eliminated their descendants.
 *
 *       The root eventually becomes the champion.
 *
 *   Therefore, being the strongest player in one sport
 *   is sufficient but not necessary to become champion.
 *
 * Key Observation 2: SCC Compression
 *   All players belonging to the same SCC can reach
 *   each other.
 *
 *   Consequently, every player in an SCC can become
 *   champion when considering only that component.
 *
 *   Instead of explicitly storing its members, represent
 *   each SCC using:
 *
 *       mn[j] = minimum strength in sport j
 *       mx[j] = maximum strength in sport j
 *       sz    = number of players in the component
 *
 *   These bounding ranges are sufficient to determine
 *   the dominance relationship between components.
 *
 * Key Observation 3: Multidimensional Dominance
 *   Consider two components L and R.
 *
 *   R completely dominates L if:
 *
 *       L.mx[j] < R.mn[j]
 *
 *   for every sport j.
 *
 *   Under this condition:
 *       - Every player in R can defeat every player in L.
 *       - No player in L can defeat any player in R.
 *       - Directed edges between components only go
 *         from R towards L.
 *
 *   Therefore, the components can remain separate SCCs.
 *
 * Key Observation 4: SCC Merging Condition
 *   Maintain components in increasing order of mn[0],
 *   representing their minimum strength in the first sport.
 *
 *   Assume L precedes R in this ordering.
 *
 *   Since L.mn[0] < R.mn[0], there exists at least one
 *   directed edge from R to L.
 *
 *   If there exists any sport j satisfying:
 *
 *       L.mx[j] > R.mn[j]
 *
 *   there also exists a directed edge from L to R.
 *
 *   Since L and R are already strongly connected internally,
 *   the existence of edges in both directions makes their
 *   union strongly connected.
 *
 *   Therefore, they must be merged into a single SCC.
 *
 *   Merge condition:
 *
 *       for every sport j:
 *           if L.mx[j] > R.mn[j]:
 *               return true
 *
 *   The problem guarantees distinct strengths within
 *   each sport, so equality does not need special handling.
 *
 * Key Observation 5: Component Merging
 *   When merging two SCCs L and R, update:
 *
 *       res.sz = L.sz + R.sz
 *
 *       res.mn[j] = min(L.mn[j], R.mn[j])
 *       res.mx[j] = max(L.mx[j], R.mx[j])
 *
 *   for every sport j.
 *
 *   No explicit adjacency lists or full component
 *   membership lists are required.
 *
 * Key Observation 6: Previously Dominated Components
 *   A player who cannot currently become champion may
 *   become a possible champion after a new player arrives.
 *
 *   Example:
 *       A = (3, 3)
 *       B = (5, 5)
 *       C = (1, 10)
 *
 *   Initially, B completely dominates A.
 *
 *   After C arrives:
 *       - C can defeat B in the second sport.
 *       - A can defeat C in the first sport.
 *       - B can defeat A.
 *
 *   These relationships form a directed cycle, making
 *   all three players members of the same SCC.
 *
 *   Therefore, dominated components must be retained
 *   because future insertions may merge them.
 *
 * Key Observation 7: Why the Last SCC Contains All Winners
 *   After resolving every merging conflict, let the ordered
 *   set contain components:
 *
 *       G[0], G[1], ..., G[m - 1]
 *
 *   For every pair of consecutive components:
 *
 *       G[i].mx[j] < G[i + 1].mn[j]
 *
 *   for all sports j.
 *
 *   By transitivity, for any p < q:
 *
 *       G[p].mx[j] < G[q].mn[j]
 *
 *   Thus, every component completely dominates all
 *   components located before it.
 *
 *   The SCC condensation graph forms a total dominance
 *   ordering, with directed edges from stronger components
 *   towards weaker components:
 *
 *       G[m - 1] -> ... -> G[1] -> G[0]
 *
 *   The final component can reach every other component.
 *
 *   All players within that final component can also
 *   reach each other because it is strongly connected.
 *
 *   Conversely, no earlier component can reach the final
 *   component, so none of its players can become champion.
 *
 *   Therefore, the complete set of possible champions
 *   is exactly the final SCC in the ordered set.
 *
 *       Answer = groups.rbegin()->sz
 *
 *   IMPORTANT:
 *       The strongest SCC is not necessarily the largest SCC.
 *       The answer is determined by reachability and
 *       dominance, NOT by maximum component size.
 *
 * Data Structures:
 *   1. Group:
 *      - sz: component size.
 *      - mn[10]: minimum strength in each sport.
 *      - mx[10]: maximum strength in each sport.
 *
 *   2. set<Group, CustomComparator>:
 *      Maintains SCCs in ascending order of mn[0].
 *
 *   Using std::array is convenient because K <= 10
 *   and avoids repeated dynamic memory allocations.
 *
 * Online Insertion and Cascade Merging:
 *   For every newly arriving player:
 *
 *   1. Initialize a singleton component cur:
 *
 *       cur.sz = 1
 *       cur.mn[j] = cur.mx[j] = strength[j]
 *
 *   2. Find the insertion position:
 *
 *       it = groups.lower_bound(cur)
 *
 *   3. Check the left neighboring component:
 *
 *       if it != groups.begin():
 *           left = prev(it)
 *
 *       If check_merge(*left, cur):
 *           - Merge left into cur.
 *           - Erase left from the set.
 *           - Restart the neighbor search.
 *
 *   4. Check the right neighboring component:
 *
 *       if it != groups.end():
 *           right = it
 *
 *       If check_merge(cur, *right):
 *           - Merge right into cur.
 *           - Erase right from the set.
 *           - Restart the neighbor search.
 *
 *   5. If neither neighbor requires merging, break.
 *
 *   6. Insert the fully merged component into the set.
 *
 *   7. Output groups.rbegin()->sz.
 *
 * Why Checking Only Adjacent Components Is Sufficient:
 *   Existing components already satisfy consistent
 *   dominance ordering on every sport.
 *
 *   Once cur is compatible with both adjacent components,
 *   transitivity guarantees compatibility with all other
 *   components in the set.
 *
 *   If a merge changes its bounding ranges, the insertion
 *   position must be recomputed because new conflicts may
 *   appear on either side.
 *
 * Important Implementation Details:
 *   - Sort components using mn[0] as the comparison key.
 *   - lower_bound(cur) directly gives the right neighbor.
 *   - prev(lower_bound(cur)) gives the left neighbor.
 *   - Check begin() and end() before accessing neighbors.
 *   - Recompute lower_bound() after every successful merge.
 *   - Insert cur only after resolving all conflicts.
 *   - Never modify an existing set key directly.
 *   - Break the merging loop when no conflict remains.
 *   - Retain previously dominated components.
 *
 * Invariants:
 *   - Every stored component is a valid SCC.
 *   - Every player belongs to exactly one stored SCC.
 *   - Components are ordered consistently on all K sports.
 *   - Consecutive components satisfy:
 *
 *       L.mx[j] < R.mn[j]
 *
 *     for every sport j.
 *
 *   - The sum of component sizes equals the number
 *     of players processed so far.
 *
 *   - The final component is the unique source SCC
 *     of the condensation graph.
 *
 * Amortized Analysis:
 *   Although a single insertion may trigger many merges,
 *   each successful merge permanently removes one
 *   existing component entry from the ordered set.
 *
 *   Each new player contributes at most one new set entry.
 *   Therefore, at most N - 1 merges occur throughout the
 *   entire execution.
 *
 *   Each dominance check and component merge costs O(K).
 *   Each ordered-set search and insertion costs O(log N),
 *   since the comparator only examines mn[0].
 *
 * Complexity Analysis:
 *   - Reading all players: O(NK)
 *   - Total number of merges: O(N)
 *   - Total dominance checks: O(NK)
 *   - Total ordered-set operations: O(N log N)
 *   - Retrieve answer per tournament: O(1)
 *
 * Time Complexity: O(N(K + log N))
 * Space Complexity: O(NK)
 *
 * General Pattern:
 *   Implicit Graph Modeling + SCC Compression +
 *   Multidimensional Dominance + Cascade Merging.
 *
 *   Exploit structural properties of a dense directed graph
 *   to maintain its SCCs online without explicitly
 *   constructing edges or running a standard SCC algorithm.
 *
 * Related Problems:
 *   - USACO 2025 January Gold: Photo Op
 *     (Two-dimensional Region Compression and Cascade Merging)
 *
 *   - CSES 1188: Bit Inversions
 *     (Dynamic Interval Splitting and Merging)
 *
 *   - USACO 2018 February Gold: Snow Boots
 *     (Monotonic Processing and Amortized Merging)
 */



// Maintain information about a Group
struct Group{
    ll sz;
    vector<ll> mn, mx;

    Group() : sz(0), mn(10), mx(10){};
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k; cin >> n >> k;

    // Observation: Perspective from Graph Theory:
    // Define: u -> v (a directed edge) if there exists a sport that u can defeat v
    // -> a player can be champion only when its node can reach all other players in the directed graph
    // -> Strongly Connected Component (SCC)

    // Observation: Supposing there is a group G where every player in that group can be the champion
    // Define: mn[i] as the smallest strength from sport i | mx[i] as the greatest strength from sport i
    // Two groups can exist independently when a group R fully dominates group L -> R.mn[i] > L.mx[i] for all sports
    // *** The problem guarantees that for a sport i, all strengths in that sport are distinct -> no need to concern the equal case
    // Example (why must retain the completely smaller group): With 2 sports, 3 players -> A(3, 3), B(5, 5), C(1, 10)
    // -> A cannot win B in the second tournament, but can be the champion in 3rd tournament where C can defeat B
    // In sum, groups must be merged when the dominance is no longer available -> maximize the number of people who can win

    // whether 2 groups can be merged
    auto check_merge = [&](const Group &L, const Group &R){
        for(ll i = 0; i < k; i++){
            if(L.mx[i] > R.mn[i]) return true;
        }
        return false;
    };

    // merge 2 groups
    auto merge = [&](const Group &L, const Group &R){
        Group res;

        // merge size
        res.sz = L.sz + R.sz;

        // update min/max strength of that group
        for(ll i = 0; i < k; i++){
            res.mn[i] = min(L.mn[i], R.mn[i]);
            res.mx[i] = max(L.mx[i], R.mx[i]);
        }
        return res;
    };

    // customed comparators for Group based on the first sport
    auto cmp = [](const Group &a, const Group &b){
        return a.mn[0] < b.mn[0];
    };
    set<Group, decltype(cmp)> groups(cmp);

    // Cascade Merging - when adding a new player
    auto add_player = [&](){
        Group cur;
        cur.sz = 1;

        // input for cur
        for(ll i = 0; i < k; i++){
            ll s; cin >> s;
            cur.mn[i] = cur.mx[i] = s;
        }

        // Start adding
        while(true){
            auto it = groups.lower_bound(cur);

            // Case 1: merge with left component (smaller)
            if(it != groups.begin()){
                auto left = prev(it);

                // check to see the viability of merging
                if(check_merge(*left, cur)){
                    cur = merge(*left, cur);
                    groups.erase(left);
                    continue; // skip after merging as cur has been changed now
                }
            }

            // Case 2: merge with right component (larger)
            if(it != groups.end()){
                auto right = it;

                if(check_merge(cur, *right)){
                    cur = merge(cur, *right);
                    groups.erase(right);
                    continue; // skip
                }
            }
            break; // No more conflicting groups
        }
        groups.insert(cur); // only insert after all possible merging
    };

    // Query: ans is the size of the strongest component
    // The strongest component is located at the end of the set
    // Online Query Processing
    for(ll i = 0; i < n; i++){
        add_player();
        cout << groups.rbegin()->sz << "\n";
    }
}

