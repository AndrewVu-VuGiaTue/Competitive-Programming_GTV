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
 * Problem: Mike and Feet
 * Platform: Codeforces
 * Problem ID: 547B
 * Link: https://codeforces.com/contest/547/problem/B
 *
 * Version 2: Single-Pass Monotonic Stack + Suffix Maximum
 *
 * Topics:
 *   - Monotonic Stack (Non-Decreasing)
 *   - Online Processing
 *   - Boundary Detection
 *   - Maximum Valid Interval
 *   - Maximum of Subarray Minimums
 *   - Sentinel Technique
 *   - Suffix Maximum Propagation
 *   - Amortized Analysis
 *
 * Approach:
 *   - Maintain a monotonic non-decreasing stack of indices.
 *   - Append a sentinel value of 0 to process all
 *     remaining elements at the end of the traversal.
 *   - Whenever the current element is strictly smaller
 *     than the element at the top of the stack:
 *       1. Retrieve the strength of the top element.
 *       2. Pop the element from the stack.
 *       3. Determine both boundaries:
 *            L = stack.top() if non-empty, otherwise -1.
 *            R = current index i.
 *       4. Calculate the valid interval length:
 *            len = R - L - 1
 *       5. Update the maximum minimum for this length:
 *            ans[len] = max(ans[len], strength)
 *   - Push the current index into the stack.
 *   - Apply suffix maximum propagation to obtain
 *     the optimal answer for every interval length:
 *       ans[k] = max(ans[k], ans[k + 1])
 *
 * Key Observations:
 *   - A pop operation indicates that the right boundary
 *     of an element has been determined.
 *   - The new stack top provides its left boundary.
 *   - Using strict comparison (>) preserves equal values
 *     and maintains a non-decreasing stack.
 *   - At least one representative among equal minimums
 *     captures the entire maximum valid interval.
 *   - If a value is the minimum of an interval of length L,
 *     it is also achievable as the minimum of a subinterval
 *     of any length k <= L.
 *   - Therefore, the answer array is non-increasing:
 *       ans[1] >= ans[2] >= ... >= ans[N]
 *   - Each index is pushed exactly once and popped
 *     at most once, ensuring linear time complexity.
 *
 * Optimization over Version 1:
 *   - Replaces boundary precomputation with online processing.
 *   - Calculates interval lengths directly upon popping.
 *   - Eliminates auxiliary L[] and R[] arrays.
 *   - Reduces four traversal passes to two:
 *       1. Single-Pass Monotonic Stack.
 *       2. Suffix Maximum Propagation.
 *   - Reduces constant factors and auxiliary memory usage
 *     while preserving optimal asymptotic complexity.
 *
 * Related Problems:
 *   - CSES 1645: Nearest Smaller Values
 *   - CSES 1142: Advertisement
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
    for(auto &x : a) cin >> x;
    a.push_back(0); // Sentinel Value
    
    // Use 2 pointers pespective approach:
    // Suppose that, at position i, a[i] (the shortest length) can expand into two directions (left, right)
    // as long as a[i] <= a[k]
    // -> The problem is broken down into L (Previous Smaller Element) and R (Next Smaller Element) using 2 monotonic stack
    // Important Observation: As a[i] is the smallest element in the interval's length of L[i] and R[i] 
    // it is also the smallest element of all the interval that has length <= [L[i], R[i]]
    
    // With the same mindset, now we apply Online Processing
    vector<ll> ans(n + 1, 0); // ans[i] carry the maximum value of interval length i

    // Online Processing
    stack<ll> st;
    for(ll i = 0; i < n; i++){
        ll cur = a[i];
        while(!st.empty() && a[st.top()] > cur){ // intentionally use > to preserve the same values in case there is a better solution
            ll strength = a[st.top()];
            st.pop(); // each time we pop -> the right upper bound cannot extend anymore
            
            // Determine both boundaries
            ll l = st.empty() ? -1 : st.top();
            ll r = i;
            ll len = r - l - 1;

            ans[len] = max(ans[len], strength);
        }
        st.push(i);
    }

    // Suffix Max to propagate the answers to missing interval
    for(ll i = n; i >= 2; i--) ans[i - 1] = max(ans[i], ans[i - 1]);
    
    for(ll i = 1; i <= n; i++) cout << ans[i] << " ";
}