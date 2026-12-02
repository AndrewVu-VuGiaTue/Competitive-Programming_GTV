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
 * Problem: Advertisement
 * Platform: CSES Problem Set
 * Problem ID: 1142
 * Link: https://cses.fi/problemset/task/1142/
 *
 * Version 2: Single-Pass Monotonic Stack
 *
 * Topics:
 *   - Monotonic Stack (Non-Decreasing)
 *   - Largest Rectangle in Histogram
 *   - Online Processing
 *   - Boundary Detection
 *   - Sentinel Technique
 *   - Amortized Analysis
 *
 * Approach:
 *   - Maintain a monotonic non-decreasing stack of indices.
 *   - Traverse the array from left to right.
 *   - Whenever the current height is smaller than the
 *     height at the top of the stack, pop and calculate
 *     the corresponding rectangular area immediately.
 *   - After popping, determine both boundaries:
 *       L = stack.top() if non-empty, otherwise -1.
 *       R = current index i.
 *   - Calculate the rectangular area:
 *       width = R - L - 1
 *       area = height * width
 *   - Maintain the maximum area throughout the traversal.
 *   - Use a sentinel of height 0 at the end of the array
 *     to process all remaining bars in the stack.
 *
 * Key Observations:
 *   - A pop operation indicates that the right boundary
 *     of a rectangle has been determined.
 *   - The new stack top provides its left boundary.
 *   - Using strict comparison (>) preserves equal heights.
 *     At least one of the equal-height bars will capture
 *     the maximum valid width for that height.
 *   - Each index is pushed exactly once and popped
 *     at most once, ensuring linear time complexity.
 *
 * Optimization over Version 1:
 *   - Replaces two boundary-finding passes and one
 *     area-calculation pass with a single traversal.
 *   - Eliminates the need for auxiliary L[] and R[] arrays.
 *   - Reduces constant factors and auxiliary memory usage
 *     while maintaining the same asymptotic complexity.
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
    ll n; cin >> n;
    vector<ll> a(n);
    for(ll i = 0; i < n; i++) cin >> a[i];

    // Sentinel value to process all the remaining bars 
    a.push_back(0); // as a[i] >= 1

    stack<ll> st;
    // Online processing
    ll ans = 0;
    for(ll i = 0; i < n + 1; i++){ // 0-index

        while(!st.empty() && a[st.top()] > a[i]){ // use > to intentionally keep all the same heights in case there is a better solution
            ll height = a[st.top()];
            st.pop();

            // Determine both boundaries
            ll L = st.empty() ? -1 : st.top();
            ll R = i;
            ll width = R - L - 1;

            ans = max(ans, width * height);
        }
        st.push(i);
    }
    cout << ans;
}

