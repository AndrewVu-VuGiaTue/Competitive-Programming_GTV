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
 * Problem: Traffic Lights
 * Problem ID: CSES 1163
 * Platform: CSES Problem Set
 * Category: Sorting and Searching
 * Link: https://cses.fi/problemset/task/1163
 *
 * Topics:
 *   - Sorted Sets
 *   - Set and Multiset
 *   - Dynamic Interval Maintenance
 *   - Breakpoint Representation
 *   - Interval Splitting
 *   - Local Updates
 *   - Binary Search
 *   - STL Iterators
 *
 * Approach:
 *   Maintain two containers:
 *     - set: stores the positions of all traffic lights.
 *     - multiset: stores the lengths of all passages
 *       between consecutive traffic lights.
 *
 *   Insert sentinel boundaries 0 and X into the set.
 *   Initially, the multiset contains only X, representing
 *   the entire street without any traffic lights.
 *
 * Key Observation:
 *   Inserting a traffic light at position pos only affects
 *   the passage containing pos.
 *
 *   Let l and r be the nearest existing breakpoints
 *   to the left and right of pos, respectively.
 *
 *   The original passage of length (r - l) is split into
 *   two smaller passages:
 *       - Left passage:  pos - l
 *       - Right passage: r - pos
 *
 * Algorithm:
 *   1. Initialize dif = {0, X} and len = {X}.
 *
 *   2. For each new traffic light at position pos:
 *      - Find it = dif.lower_bound(pos).
 *      - Obtain l = *prev(it) and r = *it.
 *      - Remove one occurrence of (r - l) from len.
 *      - Insert (pos - l) and (r - pos) into len.
 *      - Insert pos into dif.
 *      - Output the maximum passage length: *len.rbegin().
 *
 * Important Implementation Details:
 *   - Traffic light positions are guaranteed to be distinct,
 *     so only interval splitting is required.
 *   - Sentinel boundaries guarantee valid neighboring
 *     breakpoints for every insertion.
 *   - Use multiset to support duplicate passage lengths.
 *   - Use len.erase(len.find(value)) to remove exactly
 *     one occurrence of a passage length.
 *   - Keep both containers synchronized after every query.
 *
 * Invariants:
 *   - len.size() = dif.size() - 1.
 *   - The sum of all passage lengths is always X.
 *   - Each element in len corresponds to the distance
 *     between two consecutive breakpoints in dif.
 *
 * General Pattern:
 *   Dynamic Interval Maintenance using Set + Multiset.
 *   Maintain interval boundaries and their lengths separately,
 *   updating only the intervals affected by each operation.
 *
 * Related Problems:
 *   - CSES 1188: Bit Inversions (Splitting and Merging)
 *
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll x, n; cin >> x >> n;
    
    // Use a set to store the break point -> the difference between two continuous break points is the length of a passage without traffic lights
    set<ll> dif;
    multiset<ll> len; // used to query the max length of a valid passage

    dif.insert(0); dif.insert(x); // add two inital break points for processing
    len.insert(x); // inital largest length of a passage without any traffic lights is x

    while(n--){
        ll pos; cin >> pos;

        // As each position is distinct -> we do not need consider the case in which a break point has already existed
        auto it = dif.lower_bound(pos);

        auto l = *prev(it);
        auto r = *it; // already acts as the upper bound r

        dif.insert(pos); // new break point

        len.erase(len.find(r - l));
        len.insert(pos - l);
        len.insert(r - pos);

        cout << *len.rbegin() << " ";
    }
}

