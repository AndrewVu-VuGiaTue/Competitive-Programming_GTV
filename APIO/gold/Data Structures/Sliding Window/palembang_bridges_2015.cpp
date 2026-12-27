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
 * Problem: Palembang Bridges
 * Contest: APIO 2015
 * Problem 3
 * Platform: oj.uz
 * Problem ID: APIO15_bridge
 * Link: https://oj.uz/problem/view/APIO15_bridge
 *
 * Topics:
 *   - Greedy
 *   - Mathematical Optimization
 *   - Median Optimization
 *   - Convexity and Symmetry
 *   - Sorting with Custom Comparator
 *   - Prefix and Suffix Processing
 *   - Two Balanced Multisets
 *   - Running Sum
 *   - L1 Distance Minimization
 *   - Incremental Aggregation
 *
 * Approach:
 *   Midpoint Sorting + Prefix/Suffix Median Cost
 *   + Two Balanced Multisets
 *
 * Observation 1: Independent Cases
 *   - If a person's house and office are in the same zone,
 *     building bridges cannot reduce their travel distance.
 *   - Add abs(S - T) directly to the answer.
 *   - Otherwise, add the fixed river-crossing cost of 1
 *     and store the pair {S, T} for further processing.
 *
 * Observation 2: Individual Cost Function
 *   - For a bridge located at position x, the horizontal
 *     travel cost of a person is:
 *
 *         F(x) = |S - x| + |T - x|
 *
 *   - Assuming S <= T:
 *
 *         x < S       : F(x) = S + T - 2x
 *         S <= x <= T : F(x) = T - S
 *         x > T       : F(x) = 2x - S - T
 *
 *   - F(x) is convex and symmetric around the midpoint:
 *
 *         midpoint = (S + T) / 2
 *
 *   - Every position within [S, T] minimizes the
 *     individual travel cost.
 *   - The cost is non-decreasing as the distance
 *     from the midpoint increases.
 *
 * Observation 3: Single Bridge (K = 1)
 *   - The total horizontal travel cost is:
 *
 *         F(x) = sum(|S[i] - x| + |T[i] - x|)
 *
 *   - Merge all house and office coordinates into
 *     a collection of 2 * M endpoints.
 *   - The median of all endpoints minimizes the sum
 *     of absolute differences.
 *   - The optimal cost is obtained by serving every
 *     cross-zone person with a single bridge.
 *
 * Observation 4: Two Bridges (K = 2)
 *   - Suppose two bridges are located at x <= y.
 *   - Define their midpoint boundary:
 *
 *         b = (x + y) / 2
 *
 *   - A person can optimally choose the left bridge
 *     if their midpoint is <= b, and the right bridge
 *     otherwise.
 *   - In case of equal costs, either bridge is valid.
 *
 *   - Sort all cross-zone people by their midpoint:
 *
 *         (S[i] + T[i]) / 2
 *
 *   - Equivalently, sort by S[i] + T[i] to avoid
 *     floating-point arithmetic.
 *
 *   - After sorting, there exists an optimal partition
 *     where a prefix uses the first bridge and the
 *     remaining suffix uses the second bridge.
 *
 *   - This reduces the exponential number of arbitrary
 *     partitions to M + 1 possible split points.
 *
 * Data Structure: Two Balanced Multisets
 *   - Maintain two multisets, lo and hi, representing
 *     the lower and upper halves of the endpoints.
 *   - Maintain sumLow and sumHigh as their running sums.
 *
 *   - Ordering Invariant:
 *
 *         max(lo) <= min(hi)
 *
 *     whenever both multisets are non-empty.
 *
 *   - Size Invariant:
 *
 *         lo.size() == hi.size()
 *         or
 *         lo.size() == hi.size() + 1
 *
 *   - Insert each endpoint into the appropriate multiset
 *     and rebalance by transferring boundary elements.
 *   - Update running sums during insertion and transfer.
 *
 * Mathematical Derivation: Minimum Median Cost
 *   Let m be the lower median of the current endpoints.
 *
 *       cost = sum(|x - m|)
 *
 *   Since every element in lo is <= m:
 *
 *       costLow = m * lo.size() - sumLow
 *
 *   Since every element in hi is >= m:
 *
 *       costHigh = sumHigh - m * hi.size()
 *
 *   Combining both contributions:
 *
 *       cost = sumHigh - sumLow
 *              + m * (lo.size() - hi.size())
 *
 *   Each person contributes exactly two endpoints.
 *   Since queries are performed after both insertions,
 *   the total number of endpoints is always even.
 *
 *       lo.size() == hi.size()
 *
 *   Therefore:
 *
 *       cost = sumHigh - sumLow
 *
 *   The minimum cost can be queried in O(1) without
 *   explicitly retrieving the median.
 *
 * Prefix and Suffix Processing:
 *   Let M denote the number of cross-zone people.
 *
 *   - prefix[i]:
 *       Minimum cost of serving people [0, i)
 *       with a single bridge.
 *
 *   - suffix[i]:
 *       Minimum cost of serving people [i, M)
 *       with a single bridge.
 *
 *   - Compute prefix costs by incrementally inserting
 *     both endpoints of each person from left to right.
 *
 *   - Reset both multisets and running sums.
 *
 *   - Compute suffix costs by incrementally inserting
 *     both endpoints of each person from right to left.
 *
 *   - No deletion operation is required because each
 *     prefix or suffix only grows during preprocessing.
 *
 * Final Answer:
 *   - If K == 1:
 *
 *         ans += prefix[M]
 *
 *   - If K == 2:
 *
 *         ans += min(prefix[i] + suffix[i])
 *                for all 0 <= i <= M
 *
 *   - Include both empty-prefix and empty-suffix cases.
 *   - If M == 0, the additional bridge-related cost is 0.
 *
 * Key Observations:
 *   - Midpoint determines the ordering of people for
 *     bridge assignment.
 *   - Median determines the optimal bridge location
 *     within each group.
 *   - Sorting transforms an arbitrary subset partition
 *     problem into a contiguous prefix/suffix partition.
 *   - Incremental aggregation avoids recomputing median
 *     costs independently for every possible partition.
 *   - Running sums allow constant-time cost queries.
 *   - Multisets correctly handle duplicate endpoints.
 *   - Use long long for coordinates, running sums,
 *     midpoint comparisons and the final answer.
 *
 * Time Complexity: O(N log N)
 *   - Input preprocessing: O(N).
 *   - Midpoint sorting: O(M log M).
 *   - Prefix processing: O(M log M).
 *   - Suffix processing: O(M log M).
 *   - Split point enumeration: O(M).
 *   - Each insertion and rebalancing: O(log M).
 *   - Minimum cost query: O(1).
 *
 * Space Complexity: O(N)
 *   - Cross-zone pairs: O(M).
 *   - Prefix and suffix arrays: O(M).
 *   - Two multisets: O(M).
 *   - Running sums: O(1).
 *
 * Alternative Approach:
 *   - Two Heaps (Max Heap + Min Heap) + Running Sums:
 *       O(N log N) time, O(N) space.
 *   - Since no arbitrary deletion is required, heaps
 *     can replace multisets in this implementation.
 *
 * Related Problems:
 *   - CSES 1076 - Sliding Window Median.
 *   - CSES 1077 - Sliding Window Cost.
 *
 * General Pattern:
 *   Transform an expensive partition optimization into
 *   a sorted prefix/suffix decomposition, then maintain
 *   the optimal cost of each growing group incrementally.
 */



int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll k, n; cin >> k >> n;
    ll ans = 0;
    vector<pll> v;
    for(ll i = 0; i < n; i++){
        char p, q;
        ll s, t; cin >> p >> s >> q >> t;
        if(p == q) ans += abs(s - t); // Building bridge does not help reduce the cost for buildings in the same zone
        else{
            ans++; // cost = 1 to cross the river
            v.push_back({s, t});
        }
    }

    // Observation: For a bridge x, cost function for a person is:
    // F(x) = abs(P - x) + abs(Q - x)
    // Function Decomposition: Supposing that P <= Q
    // case 1: x < P -> F(x) = P + Q - 2x
    // case 2: P <= x <= Q -> F(x) = Q - P
    // case 3: x > Q -> F(x) = 2x - P - Q
    // The function reach lowest cost in range [P, Q] (derivatives: -2 to 2 -> - to + -> local min)
    // -> we want the bridge to be in this range. Specifically, the function is symmetric at mid point (P + Q) / 2

    // Observation: The hardest problem appears when it comes to K = 2
    // Supposing we build two bridges x, y
    // Midpoint: b = (x + y) / 2
    // People with mid point <= b prioritize bridge x. Otherwise (> b), prioritize y to minimize the cost
    // -> two bridges divide group of people into prefix and suffix

    // Observation: For prefix or suffix group, the min cost to reach for all of the cost in that group
    // is to find the difference between the median and themselves.
    // -> Sliding Window Median Cost -> Divide the group into low and high for querying the median
    // as use a single multiset with next(it, k) costs k operations -> TLE
    
    multiset<ll> lo, hi;
    ll sumLow = 0, sumHigh = 0; // for calculating the cost
    // cost = abs(sum(lo) - lo.size * median) + abs(sum(hi) - hi.size * median)
    // -> cost = sumHigh - sumLow + (lo - hi) * median
    // As the number of elements inserted in the window is two (left + right endpoints) -> lo.size = hi.size
    // -> cost = sumHigh - sumLow 

    // Balance function to ensure low.size() >= hi.size() and their difference in size is at most 1
    auto balance = [&](){ 
        while(lo.size() > hi.size() + 1){ // when lo.size - hi.size > 1
            ll out = *lo.rbegin();
            lo.erase(prev(lo.end()));
            hi.insert(out);
            sumLow -= out;
            sumHigh += out;
        }

        while(lo.size() < hi.size()){
            ll out = *hi.begin();
            hi.erase(hi.begin());
            lo.insert(out);
            sumLow += out;
            sumHigh -= out;
        }
    };

    // Insert function
    auto insert = [&](ll x){
        if(lo.empty() || x <= *lo.rbegin()){
            lo.insert(x);
            sumLow += x;
        }
        else{
            hi.insert(x);
            sumHigh+= x;
        }
        balance(); // balance every time insertion happens
    };

    // Function to get cost
    auto get_cost = [&](){
        return sumHigh - sumLow;
    };

    // We need to search through all the possible prefixes (n + 1) to determine the min cost
    // based on people's midpoints
    // -> Sort first -> ensuring there exists a way for prefix to use the 1st bridge, and suffix to use the 2nd
    // -> no need for rollback (N^2logN) everytime we update a prefix
    sort(v.begin(), v.end(), [](const pll &a, const pll &b){
        return a.first + a.second < b.first + b.second; // no need to divide by 2 -> avoiding floating error
    });

    // Processing Prefix and Suffix
    ll sz = v.size();
    vector<ll> prefix(sz + 1, 0);
    vector<ll> suffix(sz + 1, 0);

    // Prefix
    for(ll i = 0; i < sz; i++){
        insert(v[i].first);
        insert(v[i].second);
        prefix[i + 1] = get_cost(); // i + 1 does not include the current element i + 1 (0 - index)
    }

    // Suffix
    sumLow = sumHigh = 0; // reset
    lo.clear(); hi.clear();
    for(ll i = sz - 1; i >= 0; i--){
        insert(v[i].first);
        insert(v[i].second);
        suffix[i] = get_cost(); // i include the current element i to sz - 1 (0 - index)
    }

    if(k == 1) ans += prefix[sz]; // only one bridge is built. This is equivalent to process all bridges
    // then find the median and get cost
    else{
        ll local_ans = INF;
        for(ll i = 0; i <= sz; i++) local_ans = min(local_ans, prefix[i] + suffix[i]);
        ans += local_ans;
    }
    cout << ans;
}

