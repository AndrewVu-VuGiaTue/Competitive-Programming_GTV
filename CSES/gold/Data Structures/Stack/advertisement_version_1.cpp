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
 * Version 1: Two-Pass Monotonic Stack
 *
 * Topics:
 *   - Monotonic Stack
 *   - Previous Smaller Element (PSE)
 *   - Next Smaller Element (NSE)
 *   - Largest Rectangle in Histogram
 *   - Maximum Valid Interval
 *   - Amortized Analysis
 *
 * Approach:
 *   - Fix the height of the rectangle at a[i].
 *   - Use a monotonic increasing stack to determine:
 *       L[i]: nearest strictly smaller element to the left.
 *       R[i]: nearest strictly smaller element to the right.
 *   - The maximum valid interval containing position i
 *     is (L[i], R[i]), excluding both boundaries.
 *   - Calculate the maximum rectangular area for each i:
 *       width = R[i] - L[i] - 1
 *       area = a[i] * width
 *   - Take the maximum area over all positions.
 *
 * Key Observation:
 *   - Every optimal rectangle can be represented by
 *     choosing its minimum-height bar and expanding
 *     as far as possible in both directions.
 *   - Each element is pushed and popped at most once
 *     in each monotonic stack traversal.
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

    // Approach using 2 monotonic stacks:
    // We want to fit a rectangular with maximum area that can be put completely in the fence
    // For a position i, we have height a[i]. Imagine with the approach of two pointers
    // Expand to left and to the right of a[i] until cannot expand anymore -> reach a position k such that a[k] < a[i]
    // -> the problem is broken down into L[i], which is the rightmost position to the left of i that a[k] < a[i]
    // and R[i], which is the leftmost position position to right of i that a[k] < a[i]

    vector<ll> L(n + 1, -1), R(n + 1, -1); // used 1-index for the array
    // The state has not been reached yet ~ -1

    // Start processing L
    stack<ll> st;
    for(ll i = 0; i < n; i++){
        ll cur = a[i];
        while(!st.empty() && a[st.top() - 1] >= cur) st.pop();
        if(st.empty()) L[i] = 0; // can be expanded to the leftmost
        else L[i] = st.top();
        
        st.push(i + 1); // add current position
    }

    // Start processing R
    stack<ll>().swap(st); // Empty current stack for new processing
    for(ll i = n - 1; i >= 0; i--){
        ll cur = a[i];
        while(!st.empty() && a[st.top() - 1] >= cur) st.pop();
        if(st.empty()) R[i] = n + 1; // can be expanded to the rightmost
        else R[i] = st.top();

        st.push(i + 1);
    }

    ll ans = 0;
    for(ll i = 0; i < n; i++){
        ll width = R[i] - L[i] - 1; // -1 to exclude both strictly smaller boundaries
        // In fact, the width expand from L[i] + 1 to i and from i to R[i] - 1 -> total length = (R[i] - 1) - (L[i] + 1) + 1 = R[i] - L[i] - 1
        ans = max(ans, width * a[i]);
    }
    cout << ans;
}

