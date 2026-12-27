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
 * Version 1: Rolling DP + Two-Pass Monotonic Stack
 *
 * Topics:
 *   - Dynamic Programming
 *   - Rolling DP (Space Optimization)
 *   - Dimensionality Reduction (2D to 1D)
 *   - Monotonic Stack (Increasing)
 *   - Previous Smaller Element (PSE)
 *   - Next Smaller Element (NSE)
 *   - Largest Rectangle in Histogram
 *   - Amortized Analysis
 *
 * Key Observations:
 *   - Every valid rectangle has a unique bottom row.
 *   - Fix each row i as the bottom boundary and
 *     transform the 2D grid into a 1D histogram.
 *   - The height of column j is the number of consecutive
 *     empty cells extending upward from position (i, j).
 *   - Finding the maximum rectangle ending at row i
 *     becomes the Largest Rectangle in Histogram problem.
 *
 * DP State:
 *   - dp[i][j]: number of consecutive empty cells
 *     ending at row i in column j.
 *
 * DP Transition:
 *   - If grid[i][j] == '*':
 *       dp[i][j] = 0
 *
 *   - Otherwise:
 *       dp[i][j] = dp[i - 1][j] + 1
 *
 * Space Optimization:
 *   - The current row depends only on the previous row.
 *   - Therefore, use a 1D rolling DP array:
 *
 *       dp[j] = 0 if grid[i][j] == '*'
 *       dp[j]++ otherwise
 *
 * Approach:
 *   - Process the grid row by row.
 *
 *   Step 1: Update Histogram Heights
 *     - Reset the height to zero when encountering a tree.
 *     - Increment the height when encountering an empty cell.
 *
 *   Step 2: Boundary Precomputation
 *     - Use two monotonic increasing stack traversals
 *       to determine:
 *         L[j]: nearest strictly smaller height to the left.
 *         R[j]: nearest strictly smaller height to the right.
 *     - Use 0 and M + 1 as virtual boundaries.
 *
 *   Step 3: Calculate Local Maximum Area
 *     - Fix dp[j] as the minimum height of a rectangle.
 *     - Determine its maximum valid width:
 *
 *         width = R[j] - L[j] - 1
 *         area = dp[j] * width
 *
 *     - Take the maximum area over all columns.
 *
 *   Step 4: Update Global Answer
 *     - Maintain the maximum rectangular area
 *       across all possible bottom rows.
 *
 * Correctness:
 *   - Every valid rectangle is considered when processing
 *     its bottom row.
 *   - The histogram heights guarantee that the rectangle
 *     contains only empty cells.
 *   - PSE and NSE determine the maximum horizontal
 *     expansion for each fixed minimum height.
 *   - Therefore, taking the maximum over all columns
 *     and all bottom rows yields the optimal answer.
 *
 * Implementation Notes:
 *   - The DP array uses 0-based indexing.
 *   - The monotonic stack stores 1-based column indices.
 *   - Reset the stack before processing right boundaries.
 *   - Use >= when popping to allow expansion through
 *     columns with equal heights.
 *   - Each column is pushed and popped at most once
 *     per monotonic stack traversal.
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
    vector<ll> dp(m, 0); // as the transition depends only on the previous state -> use rolling dp, 1-D
    
    // Approach 1: L[i] = PSE(i), R[j] = NSE(i)
    ll ans = 0;
    for(ll i = 0; i < n; i++){
        // Step 1: Update histogram heights
        for(ll j = 0; j < m; j++){
            if(grid[i][j] == '*') dp[j] = 0;
            else dp[j]++;
        }
        
        // Two vectors
        vector<ll> L(m), R(m);
        stack<ll> st;

        // Processing L first
        for(ll j = 0; j < m; j++){
            ll cur = dp[j];
            while(!st.empty() && dp[st.top() - 1] >= cur) st.pop();
            if(st.empty()) L[j] = 0; // can be expanded to the leftmost
            else L[j] = st.top();
            st.push(j + 1); // add current position after processing all the previous elements
        }

        // Processing R
        stack<ll>().swap(st); // reset stack
        for(ll j = m - 1; j >= 0; j--){
            ll cur = dp[j];
            while(!st.empty() && dp[st.top() - 1] >= cur) st.pop();
            if(st.empty()) R[j] = m + 1; // can be expanded to the right most
            else R[j] = st.top();
            st.push(j + 1); // add current position after processing all the next elements
        }

        ll local_ans = 0;
        for(ll j = 0; j < m; j++){
            ll width = R[j] - L[j] - 1; // -1 to offset for double counting the position j 
            local_ans = max(local_ans, width * dp[j]);
        }
        ans = max(ans, local_ans); // update the global answer
    }
    cout << ans;
    
}

