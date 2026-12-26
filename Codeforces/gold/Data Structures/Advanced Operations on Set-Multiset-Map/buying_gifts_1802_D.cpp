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
const ll six = 1e6;
/*
 * Problem: Buying Gifts
 * Problem ID: Codeforces 1802D
 * Contest: Codeforces Round 857 (Div. 2)
 * Problem: D
 * Difficulty: 1800
 * Link: https://codeforces.com/contest/1802/problem/D
 *
 * Topics:
 *   - Greedy Algorithm
 *   - Sorting
 *   - Sorted Sets and Multiset
 *   - Suffix Maximum
 *   - Monotonic Sweep
 *   - Extremum Enumeration
 *   - Forced/Optional Partition
 *   - Predecessor and Successor Queries
 *   - Search Space Reduction
 *
 * Approach:
 *   Sort all departments by their first gift price a[i].
 *
 *   Enumerate the maximum gift price m1 of the first friend
 *   and determine the optimal maximum gift price m2 of the
 *   second friend using suffix maximum and a sorted multiset.
 *
 * Key Observation 1: Fix One Extremum
 *   Instead of enumerating all possible pairs (m1, m2),
 *   fix m1 = a[i] and optimize m2 independently.
 *
 *   After sorting, let i be the largest index assigned
 *   to the first friend.
 *
 *   This partitions the departments into three groups:
 *
 *     - j < i: Optional departments.
 *       Either a[j] or b[j] can be selected.
 *
 *     - j = i: Fixed department.
 *       a[i] must be selected to guarantee m1 = a[i].
 *
 *     - j > i: Forced departments.
 *       b[j] must be selected.
 *
 *   This partition remains complete even when multiple
 *   departments have identical a-values, since every valid
 *   assignment has a rightmost department assigned to
 *   the first friend.
 *
 * Key Observation 2: Forced Maximum
 *   Since all departments in the suffix must be assigned
 *   to the second friend, define:
 *
 *       M = max(b[j]) for all j > i
 *
 *   Therefore:
 *
 *       m2 >= M
 *
 *   Precompute a suffix maximum array:
 *
 *       suffix[i] = max(suffix[i + 1], b[i])
 *
 *   For a fixed index i:
 *
 *       M = suffix[i + 1]
 *
 *   This allows O(1) retrieval of the forced maximum.
 *
 * Key Observation 3: Optional Department Selection
 *   There are two possible strategies for determining m2:
 *
 *   Option 1:
 *       Only assign forced departments to the second friend.
 *
 *       m2 = M
 *       ans = min(ans, abs(a[i] - M))
 *
 *       This option is valid only when the suffix is non-empty.
 *
 *   Option 2:
 *       Assign one additional optional department j < i
 *       to the second friend.
 *
 *       m2 = max(M, b[j])
 *
 *       ans = min(ans, abs(a[i] - max(M, b[j])))
 *
 *   Selecting multiple optional departments is unnecessary,
 *   since only their maximum b-value affects the objective.
 *
 * Key Observation 4: Nearest Neighbor Queries
 *   For a fixed m1 = a[i], minimize:
 *
 *       f(b[j]) = abs(a[i] - max(M, b[j]))
 *
 *   Case 1: M >= a[i]
 *       The forced maximum is already at least m1.
 *       Increasing m2 cannot improve the answer.
 *
 *   Case 2: M < a[i]
 *       - If b[j] <= M, the difference remains unchanged.
 *       - If M < b[j] <= a[i], the difference decreases.
 *       - If b[j] > a[i], the difference increases.
 *
 *   Therefore, only two optional candidates are needed:
 *
 *       Successor:
 *           Smallest available b[j] >= a[i].
 *
 *       Predecessor:
 *           Largest available b[j] < a[i].
 *
 *   Both candidates can be found in O(log N) using
 *   lower_bound() on a sorted multiset.
 *
 * Data Structures:
 *   1. vector<pair<ll, ll>> departments:
 *      Stores all departments sorted by a[i].
 *
 *   2. vector<ll> suffix:
 *      Maintains the maximum b-value of each suffix.
 *
 *   3. multiset<ll> left:
 *      Maintains the b-values of optional departments
 *      strictly before the current index.
 *
 * Algorithm:
 *   1. Read all departments as pairs {a[i], b[i]}.
 *   2. Sort departments in ascending order of a[i].
 *   3. Precompute the suffix maximum array of b-values.
 *   4. Initialize an empty multiset of optional b-values.
 *
 *   5. For each department i:
 *      - Fix m1 = a[i].
 *      - Retrieve M = suffix[i + 1].
 *
 *      - If the suffix is non-empty:
 *          Update ans using abs(a[i] - M).
 *
 *      - Find it = left.lower_bound(a[i]).
 *
 *      - If it != left.end():
 *          m2 = max(M, *it).
 *          Update ans using abs(a[i] - m2).
 *
 *      - If it != left.begin():
 *          m2 = max(M, *prev(it)).
 *          Update ans using abs(a[i] - m2).
 *
 *      - Insert b[i] into left after processing all queries.
 *
 *   6. Output the minimum difference.
 *
 * Important Implementation Details:
 *   - Read input as N pairs, not two separate arrays.
 *   - Initialize suffix[N] = -1 because gift prices
 *     are non-negative and may equal zero.
 *   - Do not consider an empty suffix as a valid assignment
 *     unless an optional department is selected.
 *   - Query the multiset before inserting b[i] to prevent
 *     selecting both gifts from the same department.
 *   - Check predecessor and successor independently.
 *   - lower_bound() returning end() does not imply that
 *     a valid predecessor does not exist.
 *   - Update the answer immediately for each candidate
 *     to avoid overwriting a potentially better result.
 *   - A regular set can replace the multiset because
 *     frequencies and deletion operations are unnecessary.
 *
 * Invariants:
 *   - At the beginning of iteration i:
 *       left contains exactly b[0], b[1], ..., b[i - 1].
 *
 *   - suffix[i + 1] represents the maximum b-value
 *     among all forced departments.
 *
 *   - The current department is excluded from both
 *     the optional prefix and the forced suffix.
 *
 *   - Every evaluated candidate represents a feasible
 *     assignment with at least one gift for each friend.
 *
 * General Pattern:
 *   Fix One Extremum + Forced/Optional Partition +
 *   Monotonic Sweep + Nearest Neighbor Queries.
 *
 *   Instead of optimizing two dependent extrema
 *   simultaneously, enumerate one extremum to derive
 *   mandatory constraints on the other.
 *
 *   Sorting creates a monotonic partition, allowing
 *   suffix preprocessing and dynamic sorted-set queries.
 *
 * Related Problems:
 *   - CSES 1091: Concert Tickets
 *     (Dynamic Predecessor Queries)
 *
 *   - CSES 1632: Movie Festival II
 *     (Greedy and Compatible Predecessor Selection)
 *
 *   - Codeforces 1474C: Array Destruction
 *     (Initial State Enumeration and Forced Choices)
 *
 * Complexity Analysis:
 *   - Sorting: O(N log N)
 *   - Suffix maximum preprocessing: O(N)
 *   - Nearest neighbor query: O(log N)
 *   - Multiset insertion: O(log N)
 *   - Total sweep: O(N log N)
 *
 * Time Complexity: O(N log N) per test case
 * Space Complexity: O(N)
 */


 
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll t; cin >> t;
    while(t--){
        ll n; cin >> n;
        vector<pll> departments;
        for(ll i = 0; i < n; i++){
            ll a, b; cin >> a >> b;
            departments.push_back({a, b});
        }

        // Observation: Ingrain a price a[i], other departments are divided into prefix and suffix
        // Prefix: the maximum price is now the max of prefix, including a[i]
        // To handle maximum of a[i] without rollback -> sort
        sort(departments.begin(), departments.end());

        // Supposing that a[i] is the fixed point after departments sorted according to the order of value of a[i]
        // For j < i: now we have an "optional" array to choose b[j] to minimize the difference
        // For j > i: we must choose b[i] if a[i] < a[j] -> b[j] belongs to "forced" array
        // *if a[j] <= a[i] -> we still have the capability to keep a[i] while having more flexibility
        // as b[j] now is in "optional" array for us to choose -> ensure completeness
        // In sum: There are 2 options:
        // Option 1: Use forced departments (in the suffx)
        // Option 2: Select an additional b in the prefix (optional array)

        // For the suffix we only need to access to the maximum b[i] -> suffix array
        vector<ll> suffix(n + 1, -1); // sentinel value -1 as the price can be 0
        for(ll i = n - 1; i >= 0; i--) suffix[i] = max(suffix[i + 1], departments[i].second);

        multiset<ll> left; // use a multiset to query the maximum in "optional" array
        ll ans = INF;
        for(ll i = 0; i < n; i++){
            auto [a, b] = departments[i];

            // Max b[i] in suffix
            ll M = suffix[i + 1];

            // Option 1: Use forced departments
            if(M != -1) ans = min(ans, abs(M - a));
            
            // Option 2: Use an additional b[i] from the prefix
            auto it = left.lower_bound(a);

            // If there exists a valid value
            // Case 1: if M > a[i], choosing M is optimized, as m2 >= M > m1 >= a[i]
            // Increasing m2 -> larger difference
            // Case 2: if M < a[i], find if there exists any value M < b[j] <= a[i] -> smaller difference
            if(it != left.end()){
                ll m2 = max(M, *it);
                ans = min(ans, abs(m2 - a));
            } 
            if(it != left.begin()){
                ll m2 = max(M, *prev(it));
                ans = min(ans, abs(m2 - a));
            }

            left.insert(b); // add current department after processing
        }
        cout << ans << "\n";
    }
}

