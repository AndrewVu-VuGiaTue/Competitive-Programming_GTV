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
 * Problem: Dishwashing
 * Contest: USACO 2019 February - Gold
 * Problem: 2
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=922
 *
 * Version 2: Array Mapping + Multiple Monotonic Stacks
 *
 * Topics:
 *   - Greedy Algorithm
 *   - Monotonic Stack (Decreasing)
 *   - Online Value Mapping
 *   - Direct Array Lookup
 *   - Bounded Value Domain
 *   - Lazy Removal
 *   - Forced Operations
 *   - Greedy Stays Ahead
 *   - Amortized Analysis
 *
 * Data Structures:
 *   - bottom[x]: bottom value of the target stack for dish x.
 *   - mp[b]: monotonic decreasing stack with bottom b.
 *   - max_washed: maximum value among all washed dishes.
 *   - vector<vector<ll>> is used to simulate multiple stacks
 *     while reducing memory overhead.
 *
 * Key Observations:
 *   - Every soapy stack must be strictly decreasing
 *     from bottom to top.
 *   - Reading all active stacks from left to right and
 *     top to bottom must produce an increasing sequence.
 *   - Since dish labels form a permutation of [1, N],
 *     an array can replace the ordered map.
 *   - When a new stack with bottom cur is created,
 *     all smaller, previously unmapped values can be
 *     assigned to that stack.
 *   - Each position in the mapping array is assigned
 *     at most once throughout the entire traversal.
 *
 * Approach:
 *   - Process each dish sequentially from left to right.
 *
 *   Step 1: Invalid Prefix Detection
 *     - If cur < max_washed, terminate immediately
 *       and return the number of processed dishes.
 *
 *   Step 2: Online Backward Mapping
 *     - Assign all consecutive unmapped values starting
 *       from cur and moving backward:
 *
 *       for(j = cur; j >= 1 && bottom[j] == 0; j--)
 *           bottom[j] = cur;
 *
 *     - Previously assigned mappings remain unchanged.
 *
 *   Step 3: Direct Stack Lookup
 *     - Retrieve the target stack in O(1):
 *
 *       b = bottom[cur]
 *
 *   Step 4: Forced Washing
 *     - Pop all blocking dishes smaller than cur
 *       from the target stack.
 *     - Update max_washed after each pop.
 *
 *   Step 5: Insertion
 *     - Push cur into its target stack.
 *
 * Lazy Removal:
 *   - When a blocking dish is washed, all stacks preceding
 *     its stack must also have been washed.
 *   - Every dish in those preceding stacks is smaller
 *     than the blocking dish.
 *   - Updating max_washed therefore implicitly invalidates
 *     all preceding stacks.
 *   - These stacks can remain in memory because any
 *     future dish assigned to them would violate
 *     the max_washed boundary.
 *   - No explicit stack deletion or mapping update
 *     is required.
 *
 * Greedy Correctness:
 *   - Each dish must be placed into the first available
 *     stack with a bottom value greater than itself,
 *     or create a new stack if none exists.
 *   - Washing blocking dishes is unavoidable.
 *   - Delaying unnecessary washing preserves maximum
 *     flexibility for future dishes.
 *   - Lazy removal preserves the same logical state
 *     as explicitly washing all preceding stacks.
 *
 * Optimization over Version 1:
 *   - Replaces ordered map with direct array mapping.
 *   - Eliminates O(log N) upper_bound queries.
 *   - Replaces explicit stack deletion with lazy removal.
 *   - Each mapping position is assigned at most once.
 *   - Each dish is pushed once and popped at most once.
 *   - Improves total time complexity from O(N log N)
 *     to optimal O(N).
 *
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 *
 * Reference:
 *   - USACO Guide Gold: Stacks
 *   - https://usaco.guide/gold/stacks?lang=cpp
 */

 

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("dishes.in", "r", stdin);
    freopen("dishes.out", "w", stdout);
    ll n; cin >> n;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // Approach: Mapping Array + Many Monotonic Stacks ~ O(N)
    // Observation: use bottom[x] to find the label of the stack in which dish x belongs to
    // When a new stack with bottom cur is created, assign all smaller, previously unmapped values to this stack.
    vector<ll> bottom(n + 1, 0);

    // Multiple Monotonic Stacks
    vector<vector<ll>> mp(n + 1);
    ll max_washed = -1;

    for(ll i = 0; i < n; i++){
        ll cur = a[i];
        // Case 1: Invalid prefix
        if(cur < max_washed){
            cout << i;
            return 0;
        }

        // Online backward processing. Each position is assigned at most once
        for(ll j = cur; j >= 1 && bottom[j] == 0; j--) bottom[j] = cur;

        // retrieve the bottom the current dish
        ll b = bottom[cur];
        
        // forced washing
        // Smaller stacks are implicitly washed through the max_washed boundary
        while(!mp[b].empty() && mp[b].back() < cur){
            max_washed = max(max_washed, mp[b].back());
            mp[b].pop_back();
        }

        // insert the current dish
        mp[b].push_back(cur);
    }
    cout << n;
    
}

