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
 * Problem: Modern Art 2
 * Contest: USACO 2017 US Open - Gold
 * Problem: 3
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=743
 *
 * Topics:
 *   - Stack
 *   - Active Interval Tracking
 *   - First and Last Occurrence
 *   - Nested Intervals
 *   - Interval Validation
 *   - Maximum Nesting Depth
 *   - Sweep Line
 *   - Amortized Analysis
 *
 * Key Observations:
 *   - Each non-zero color can be used to paint at most
 *     one contiguous interval.
 *   - The minimum required painting interval of color c
 *     is [L[c], R[c]], where:
 *       L[c]: first occurrence of color c.
 *       R[c]: last occurrence of color c.
 *   - Valid painting intervals must be either disjoint
 *     or completely nested.
 *   - Crossing intervals cannot produce a valid painting.
 *   - The visible color at every position must match
 *     the innermost active interval.
 *   - Nested intervals follow the Last In, First Out
 *     (LIFO) property of a stack.
 *
 * Approach:
 *   - Precompute the first and last occurrences
 *     of every non-zero color.
 *   - Traverse the canvas from left to right.
 *   - Maintain a stack of currently active colors.
 *
 *   Step 1: Handle Blank Cells
 *     - If cur == 0, the stack must be empty.
 *     - Otherwise, a painted interval covers a blank cell,
 *       making the painting impossible.
 *
 *   Step 2: Open an Interval
 *     - If i == L[cur], push cur into the stack.
 *
 *   Step 3: Validate Visible Color
 *     - If the stack is empty or stack.top() != cur,
 *       the current painting is invalid.
 *     - The stack top represents the innermost active
 *       interval and therefore the visible paint layer.
 *
 *   Step 4: Update Maximum Nesting Depth
 *     - Maintain the maximum number of simultaneously
 *       active intervals:
 *
 *       ans = max(ans, stack.size())
 *
 *   Step 5: Close an Interval
 *     - If i == R[cur], pop the current color.
 *
 * Invalid Conditions:
 *   - A blank cell lies inside an active painting interval.
 *   - Two painting intervals cross each other.
 *   - A visible color differs from the innermost
 *     active interval, even if the intervals are nested.
 *
 * Correctness:
 *   - Outer intervals must be painted before the
 *     intervals nested inside them.
 *   - Each additional nesting level requires at least
 *     one additional painting round.
 *   - Intervals at the same nesting depth are disjoint
 *     and can be painted simultaneously.
 *   - Therefore, the minimum number of painting rounds
 *     equals the maximum nesting depth.
 *
 * Implementation Notes:
 *   - Color 0 represents a blank cell, not a paint color.
 *   - Never push color 0 into the stack.
 *   - Process operations in the following order:
 *
 *       Open -> Validate -> Update Answer -> Close
 *
 *   - Updating the answer before popping ensures that
 *     single-cell intervals are counted correctly.
 *   - Initialize ans = 0 to handle an entirely blank canvas.
 *   - Each color is pushed and popped at most once.
 *   - This approach uses a regular stack rather than
 *     a monotonic stack, since ordering is determined
 *     by interval nesting instead of numerical values.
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
    freopen("art2.in", "r", stdin);
    freopen("art2.out", "w", stdout);
    ll n; cin >> n;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // Observation: a color is used at most once to paint an interval [l, r]
    // Mark L(c) as the first occurrence of color c and R(c) as the last occurence of color c
    // Invalid Conditions:
    // Case 1: 0 lying between L(c) and R(c)
    // Case 2: Two ranges L, R of colors intersect
    // Valid Conditions:
    // Valid intervals must be either disjoint or nested
    // The visible color must match the innermost active interval at every position
    // L(1) < L(2) <= R(2) < R(1) -> Last In First Out feature of Stack

    // Precompute L(c), R(c)
    vector<ll> L(n + 1, INF), R(n + 1, -1);
    for(ll i = 0; i < n; i++){
        ll cur = a[i];
        L[cur] = min(L[cur], i);
        R[cur] = max(R[cur], i);
    }

    // Stack is used to store the current active colors (open interval)
    stack<ll> st;
    // the maximum length of the stack is the minimum rounds, 
    // as each color represents an interval overlapping another or lying inside another
    ll ans = 0;

    for(ll i = 0; i < n; i++){
        ll cur = a[i];

        // Invalid condition: 0 lying within a current opening interval
        // *all intervals needs closing before reaching 0. Otherwise, leading to invalid
        if(cur == 0){
            if(!st.empty()){
                cout << -1;
                return 0;
            }
            continue; // this is a valid position if all previous intervals have been closed
        }

        // Open an interval
        if(L[cur] == i) st.push(cur);
        
        // Invalid condition: crossing
        // the last one to be opened needs closing first
        if(st.empty() || st.top() != cur){
            cout << -1;
            return 0;
        }

        ans = max(ans, (ll)st.size());

        // Close an interval
        if(R[cur] == i) st.pop();
    }
    cout << ans;
}

