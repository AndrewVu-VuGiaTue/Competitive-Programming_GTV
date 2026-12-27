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
 * Problem: Maximum Building I
 * Platform: CSES Problem Set
 * Problem ID: 1147
 * Link: https://cses.fi/problemset/task/1147/
 *
 * Version 2: Rolling DP + Single-Pass Monotonic Stack
 *
 * Topics:
 *   - Dynamic Programming
 *   - Rolling DP (Space Optimization)
 *   - Dimensionality Reduction (2D to 1D)
 *   - Monotonic Stack (Non-Decreasing)
 *   - Largest Rectangle in Histogram
 *   - Online Processing
 *   - Calculate on Pop
 *   - Sentinel Technique
 *   - Amortized Analysis
 *
 * Key Observations:
 *   - Every valid rectangle has a unique bottom row.
 *   - Fix each row as the bottom boundary and transform
 *     the 2D grid into a 1D histogram.
 *   - Each histogram bar represents the number of
 *     consecutive empty cells extending upward.
 *   - Finding the maximum rectangle ending at each row
 *     becomes the Largest Rectangle in Histogram problem.
 *
 * DP State:
 *   - dp[i][j]: number of consecutive empty cells
 *     ending at position (i, j).
 *
 * DP Transition:
 *   - If grid[i][j] == '*':
 *       dp[i][j] = 0
 *
 *   - Otherwise:
 *       dp[i][j] = dp[i - 1][j] + 1
 *
 * Space Optimization:
 *   - Since the current row depends only on the previous
 *     row, maintain a 1D rolling DP array:
 *
 *       dp[j] = 0 if grid[i][j] == '*'
 *       dp[j]++ otherwise
 *
 * Approach:
 *   - Process the grid sequentially from top to bottom.
 *
 *   Step 1: Update Histogram Heights
 *     - Reset the height to zero when encountering a tree.
 *     - Increment the height when encountering an empty cell.
 *
 *   Step 2: Single-Pass Monotonic Stack
 *     - Maintain a monotonic non-decreasing stack
 *       of column indices.
 *     - Whenever the current height is strictly smaller
 *       than the height at the top of the stack:
 *
 *         1. Retrieve the height of the top element.
 *         2. Pop the element from the stack.
 *         3. Determine both boundaries:
 *              L = stack.top() if non-empty, otherwise -1
 *              R = current column index j
 *         4. Calculate the valid rectangular area:
 *              width = R - L - 1
 *              area = height * width
 *         5. Update the local maximum area.
 *
 *     - Push the current column index into the stack.
 *
 *   Step 3: Update Global Answer
 *     - Take the maximum rectangular area across
 *       all possible bottom rows.
 *
 * Sentinel Technique:
 *   - Allocate the DP array with size M + 1.
 *   - Set dp[M] = -1 as a virtual right boundary.
 *   - Since every actual histogram height is non-negative,
 *     the sentinel forces all remaining bars to be popped.
 *   - Traverse column indices from 0 through M, inclusive.
 *
 * Key Stack Properties:
 *   - A pop operation determines the right boundary
 *     of the rectangle associated with the popped bar.
 *   - The new stack top determines its left boundary.
 *   - Using strict comparison (>) preserves equal heights
 *     and maintains a non-decreasing stack.
 *   - At least one representative among equal-height bars
 *     captures the entire maximum valid interval.
 *   - Each column index is pushed once and popped
 *     at most once per histogram traversal.
 *
 * Correctness:
 *   - Every valid rectangle is considered when processing
 *     its bottom row.
 *   - The histogram guarantees that the rectangle
 *     contains only empty cells.
 *   - Online boundary detection calculates all necessary
 *     rectangular candidates without explicit L[] and R[]
 *     arrays.
 *   - Taking the maximum area across all histograms
 *     therefore produces the optimal answer.
 *
 * Optimization over Version 1:
 *   - Replaces two boundary-finding passes and one
 *     area-calculation pass with a single stack traversal.
 *   - Eliminates auxiliary L[] and R[] arrays.
 *   - Calculates rectangular areas immediately upon popping.
 *   - Reduces constant factors and auxiliary memory usage
 *     while preserving optimal asymptotic complexity.
 *
 * Time Complexity: O(N * M)
 * Auxiliary Space Complexity: O(M)
 * Total Space Complexity: O(N * M), including the grid.
 *
 * Related Problems:
 *   - CSES 1645: Nearest Smaller Values
 *   - CSES 1142: Advertisement
 *   - Codeforces 547B: Mike and Feet
 *
 * Reference:
 *   - USACO Guide Gold: Stacks
 *   - https://usaco.guide/gold/stacks?lang=cpp
 */


 
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m; cin >> n >> m;
    vector<string> grid(n);
    for(auto &x : grid) cin >> x;

    // Observation: For each row, fix row i
    // -> transform the problem into finding maximum area of a rectangle in 1D array
    // The height of each rectangle is calculated from row i to the top
    
    // Observation: Height Calculation
    // Every time, when i updates, we do not need to recompute the height from top to row i
    // -> Use a dp transition to calculate the height. The recurrence:
    // dp[i][j] = 0 if grid[i][j] = "*" | dp[i - 1][j] + 1 if grid is free
    vector<ll> dp(m + 1, 0); // as the transition depends only on the previous state -> use rolling dp, 1-D
    
    // Approach 2: Single-pass Monotonic Stack ~ Online Processing
    // Now we need a sentinel value in dp -> dp size to m + 1
    ll ans = 0;
    for(ll i = 0; i < n; i++){
        // Step 1: Update histogram heights
        for(ll j = 0; j < m; j++){
            if(grid[i][j] == '*') dp[j] = 0;
            else dp[j]++;
        }
        dp[m] = -1; // sentinel value

        // Online Processing
        stack<ll> st;
        ll local_ans = 0;
        for(ll j = 0; j <= m; j++){
            ll cur = dp[j];
            // Stack is in increasing order
            while(!st.empty() && dp[st.top()] > cur){ // Use > to retain flexibility in case there is a better solution
                ll height = dp[st.top()];
                st.pop(); // delete obsolete value

                // Determine both boundaries
                ll L = st.empty() ? -1 : st.top();
                ll R = j;
                ll width = R - L - 1;
                local_ans = max(local_ans, width * height);
            }
            st.push(j); // Only push the current only after processing all the previous elements
        }
        ans = max(ans, local_ans);
    }
    cout << ans;
}

