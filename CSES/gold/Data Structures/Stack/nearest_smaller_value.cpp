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
 * Problem: Nearest Smaller Values
 * Platform: CSES Problem Set
 * Problem ID: 1645
 * Link: https://cses.fi/problemset/task/1645/
 *
 * Topics:
 *   - Stack
 *   - Monotonic Stack (Increasing)
 *   - Nearest Smaller Element
 *   - Amortized Analysis
 *
 * Approach:
 *   - Maintain a monotonically increasing stack of
 *     pairs {value, index}.
 *   - For each element a[i], pop all elements whose
 *     values are greater than or equal to a[i].
 *   - If the stack is empty, the answer is 0.
 *   - Otherwise, the top of the stack contains the
 *     nearest strictly smaller element to the left.
 *   - Push the current element with its 1-based index.
 *
 * Key Observation:
 *   - If j < i and a[j] >= a[i], then a[j] can be
 *     permanently discarded because a[i] is closer
 *     to future elements and has a smaller or equal value.
 *   - Each element is pushed exactly once and popped
 *     at most once, ensuring linear time complexity.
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

    // Using a stack<pair> to store {val, idx}
    // For a position i, we will remove all the value on the stack until reach a value smaller
    // If not -> -1. The approach ensure O(n) as each position is pushed into stack and removed from the stack at most once
    
    stack<pll> st;
    for(ll i = 0; i < n; i++){
        ll cur = a[i];
        
        while(!st.empty() && st.top().first >= cur) st.pop();
        
        // There is not any numbers satisfying
        if(st.empty()) cout << 0 << " ";
        else cout << st.top().second << " ";
        
        // push the current position
        st.push({cur, i + 1});
    }
}

