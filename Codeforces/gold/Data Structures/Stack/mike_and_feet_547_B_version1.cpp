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
 * Version 1: Two-Pass Monotonic Stack + Suffix Maximum
 *
 * Topics:
 *   - Monotonic Stack (Increasing)
 *   - Previous Smaller Element (PSE)
 *   - Next Smaller Element (NSE)
 *   - Maximum Valid Interval
 *   - Maximum of Subarray Minimums
 *   - Suffix Maximum Propagation
 *   - Amortized Analysis
 *
 * Approach:
 *   - Instead of fixing the interval length, fix a[i]
 *     as the minimum element of an interval.
 *   - Use two monotonic increasing stack traversals
 *     to determine:
 *       L[i]: nearest strictly smaller element to the left.
 *       R[i]: nearest strictly smaller element to the right.
 *   - The maximum valid interval containing i is:
 *       [L[i] + 1, R[i] - 1]
 *   - Calculate its maximum valid length:
 *       len = R[i] - L[i] - 1
 *   - Update the maximum minimum value for this length:
 *       ans[len] = max(ans[len], a[i])
 *   - Apply suffix maximum propagation from larger
 *     intervals to smaller intervals:
 *       ans[k] = max(ans[k], ans[k + 1])
 *
 * Key Observations:
 *   - If a[i] is the minimum of an interval of length len,
 *     it can also be the minimum of a subinterval of
 *     any length k <= len that contains position i.
 *   - Therefore, the answer array is monotonically
 *     non-increasing:
 *       ans[1] >= ans[2] >= ... >= ans[N]
 *   - Suffix maximum propagation fills missing answers
 *     and ensures the optimal answer for every length.
 *   - Each index is pushed exactly once and popped
 *     at most once in each stack traversal.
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
    
    // Use 2 pointers pespective approach:
    // Suppose that, at position i, a[i] (the shortest length) can expand into two directions (left, right)
    // as long as a[i] <= a[k]
    // -> The problem is broken down into L (Previous Smaller Element) and R (Next Smaller Element) using 2 monotonic stack
    // Important Observation: As a[i] is the smallest element in the interval's length of L[i] and R[i] 
    // it is also the smallest element of all the interval that has length <= [L[i], R[i]]
    vector<ll> L(n, -1), R(n, n); // use 0-index

    // Processing L 
    stack<ll> st;
    for(ll i = 0; i < n; i++){
        ll cur = a[i];
        while(!st.empty() && a[st.top()] >= cur) st.pop();
        if(st.empty()) L[i] = -1;
        else L[i] = st.top();
        st.push(i);
    }

    // Processing R
    stack<ll>().swap(st); // reset stack for a new process
    for(ll i = n - 1; i >= 0; i--){
        ll cur = a[i];
        while(!st.empty() && a[st.top()] >= cur) st.pop();
        if(st.empty()) R[i] = n;
        else R[i] = st.top();
        st.push(i);
    }   

    // Start processing different intervals' length
    vector<ll>ans(n + 1, 0);
    for(ll i = 0; i < n; i++){
        ll len = R[i] - L[i] - 1;
        ans[len] = max(a[i], ans[len]);
    }

    // Start from longest interval to obtain all information needed for the smaller
    for(ll i = n; i >= 1; i--){
        ans[i - 1] = max(ans[i], ans[i - 1]);
    }

    for(ll i = 1; i <= n; i++) cout << ans[i] << " ";
    
}