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
 * Problem: D. Irrigation
 * Platform: Codeforces
 * Contest: Codeforces Round #565 (Div. 3)
 * Problem ID: 1181D
 * Link: https://codeforces.com/contest/1181/problem/D
 *
 * Topics:
 *   - Fenwick Tree (Binary Indexed Tree - BIT)
 *   - Offline Query Processing
 *   - Frequency Counting
 *   - Greedy
 *   - Cycle Observation
 *   - Binary Search (First True)
 *   - Order Statistics (Finding K-th Element)
 *   - Monotonic Pointer
 *   - Amortized Analysis
 *
 * Approach:
 *   1. Count the initial frequency of each city.
 *   2. Sort cities by their initial frequencies.
 *   3. Store and sort queries by their requested years while
 *      preserving their original indices.
 *   4. Divide the irrigation process into phases:
 *        - Each phase contains a group of active cities having
 *          the same minimum frequency at the beginning.
 *        - Within a phase, cities are selected cyclically
 *          in increasing order of their IDs.
 *        - New cities become active when the minimum frequency
 *          reaches their initial frequencies.
 *   5. Maintain the active cities using a Fenwick Tree:
 *        - 0: inactive city.
 *        - 1: active city.
 *   6. Skip entire phases mathematically instead of simulating
 *      each individual year.
 *   7. Locate the phase containing each query and calculate
 *      the corresponding rank within its cycle.
 *   8. Use Binary Search on Fenwick prefix sums to find
 *      the rank-th active city.
 *   9. Output answers in the original query order.
 *
 * Key Observations:
 *   - Active cities are selected cyclically in increasing
 *     order of their IDs throughout each phase.
 *
 *   - Phase duration:
 *       T = s * (g - f)
 *       where:
 *         s = number of active cities
 *         f = current minimum frequency
 *         g = next frequency level
 *
 *   - Convert the requested year into a zero-indexed offset:
 *       time = k - n - 1
 *
 *   - Convert the global offset into a local cycle rank:
 *       rank = (time - phase_start) % s + 1
 *
 *   - Finding the rank-th active city is equivalent to finding
 *     the smallest index x such that:
 *       prefix(x) >= rank
 *
 *   - The active group only expands and never shrinks.
 *     Each city is activated exactly once.
 *
 *   - Once all cities become active, the process repeats
 *     indefinitely in the order 1, 2, ..., m.
 *
 *   - Coordinate compression is unnecessary because city IDs
 *     already belong to the range [1, m].
 *
 * Complexity:
 *   - Frequency Counting: O(N + M)
 *   - Sorting Cities: O(M log M)
 *   - Sorting Queries: O(Q log Q)
 *   - Total Phase Transitions: O(M)
 *   - Fenwick Tree Activations: O(M log M)
 *   - Finding K-th Element: O(log^2 M) per query
 *
 *   - Total Time:
 *       O(N + M log M + Q log Q + Q log^2 M)
 *
 *   - Space: O(N + M + Q)
 *
 * Potential Optimization:
 *   - Replace Binary Search + Fenwick Prefix Sum with
 *     Fenwick Binary Lifting to find the K-th element
 *     directly in O(log M).
 */


 
// Fenwick Tree
struct Fenwick{
    ll n;
    vector<ll> tree;
    Fenwick(ll n) : n(n), tree(n + 1, 0){};

    // Update: log N
    void update(ll i, ll val){
        for(; i <= n; i += i & -i) tree[i] += val;
    }

    // Prefix sum: log N
    ll prefix(ll i){
        ll res = 0;
        for(; i > 0; i -= i & -i) res += tree[i];
        return res;
    }

    // Query: log N
    ll query(ll l, ll r){
        return prefix(r) - prefix(l - 1);
    }
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m, q; cin >> n >> m >> q;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // Offline Queries Processing
    vector<pll> queries(q);
    for(ll i = 0; i < q; i++){
        ll k; cin >> k;
        // Store i to maintain the orginal order of query after sorting
        // k - n - 1 to offset the year to 0 - indexed since the introduction of new rules
        queries[i] = {k - n - 1, i};
    }
    // Prioritize processing the query with the least value of year
    sort(queries.begin(), queries.end());

    // Observation: Select in the group of cities with lowest frequency
    // -> Use a fenwick tree to dynamically maintain which city is in the group (range: 1 -> m)
    // active[i] = 0 (not in) | active[i] = 1 (in)
    Fenwick fw(m);

    // Observation: Supposing that T is the time to add new cities in the group of lowest frequency
    // T = s * (g - f), with s is the number of current city in the group
    // g: next lowest frequency until new cities join, f: lowest current frequency
    // Using the offset 0 - index from the query:
    // rank = t[i] % s + 1 -> the problem turns into finding k_th element (rank) in the group of lowest frequency
    
    // Use first_true + fenwick to find k_th element
    auto first_true = [&](ll lo, ll hi, auto f){
        while(lo < hi){
            ll mid = lo + (hi - lo) / 2;
            if(f(mid)) hi = mid;
            else lo = mid + 1;
        }
        return lo;
    };
    
    // Finding city with lowest frequency bit with frequency array + sort (offline processing)
    vector<ll> freq(m + 1, 0);
    for(ll i = 0; i < n; i++) freq[a[i]]++;
    vector<pll> cities;
    for(ll i = 1; i <= m; i++) cities.push_back({freq[i], i});
    sort(cities.begin(), cities.end()); 

    // Initiate Fenwick Tree after first n city
    // 1st Phase. Define a phase as the milestone when new cities are added
    ll cur_freq = cities[0].first;
    ll ptr = 0;
    ll phase_start = 0;
    while(ptr < m && cur_freq == cities[ptr].first){
        fw.update(cities[ptr].second, 1);
        ptr++;
    }

    // Start processing queries
    vector<ll> ans(q, -INF);
    for(auto &qr : queries){
        ll time = qr.first;
        ll idx = qr.second;

        // Find the phase containing the current query
        while(ptr < m){
            ll next_freq = cities[ptr].first;

            // Number of years before the next phase
            ll duration = ptr * (next_freq - cur_freq);

            // If the current query belongs to this phase
            if(time < phase_start + duration) break;

            // Skip the entire phase
            phase_start += duration;
            cur_freq = next_freq;

            // Activate all cities at the new frequency level
            while(ptr < m && cities[ptr].first == cur_freq){
                fw.update(cities[ptr].second, 1);
                ptr++;
            }
        }
        
        // Find the rank
        ll rank = (time - phase_start) % ptr + 1;

        // Update answer
        ans[idx] = first_true(1, m, [&](ll x){
            return fw.prefix(x) >= rank;
        });
    }
    for(auto &x : ans) cout << x << "\n";
}

