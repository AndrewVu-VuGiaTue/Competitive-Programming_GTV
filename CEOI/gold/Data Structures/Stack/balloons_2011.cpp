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
 * Problem: Balloons
 * Contest: CEOI 2011
 * Platform: oj.uz
 * Problem ID: CEOI11_bal
 * Link: https://oj.uz/problem/view/CEOI11_bal
 *
 * Topics:
 *   - Monotonic Stack (Decreasing)
 *   - Computational Geometry
 *   - Pythagorean Theorem
 *   - Circle Tangency
 *   - Geometric Constraint
 *   - Dominance Property
 *   - Online Processing
 *   - Amortized Analysis
 *
 * Geometric Observation:
 *   - Consider two circles with radii r[i] and r[j],
 *     tangent to the x-axis at positions x[i] and x[j].
 *   - To prevent the circles from overlapping:
 *
 *       (x[i] - x[j])^2 + (r[i] - r[j])^2
 *           >= (r[i] + r[j])^2
 *
 *   - Simplifying the inequality gives:
 *
 *       (x[i] - x[j])^2 >= 4 * r[i] * r[j]
 *
 *   - Therefore, the maximum feasible radius is:
 *
 *       r[i] <= (x[i] - x[j])^2 / (4 * r[j])
 *
 * Approach:
 *   - Maintain a monotonic decreasing stack of balloon
 *     indices based on their finalized radii.
 *   - Process balloons from left to right.
 *   - For each balloon i, repeatedly consider the
 *     balloon j at the top of the stack.
 *   - Update the current radius using the geometric
 *     constraint:
 *
 *       d = x[i] - x[j]
 *       r[i] = min(r[i], d * d / (4 * r[j]))
 *
 *   - Apply the dominance property after updating:
 *       + If r[i] >= r[j], pop j from the stack.
 *       + Otherwise, terminate the while loop.
 *   - Push the current balloon into the stack after
 *     determining its maximum feasible radius.
 *
 * Key Observations:
 *   - If r[i] >= r[j] and x[i] > x[j], balloon i
 *     imposes a tighter radius constraint than balloon j
 *     on every future balloon.
 *   - Therefore, balloon j can be permanently discarded.
 *   - If r[i] < r[j], all balloons preceding j are
 *     guaranteed not to overlap with balloon i,
 *     since they already do not overlap with balloon j.
 *   - Unlike conventional monotonic stack problems,
 *     the current value may change dynamically during
 *     stack processing.
 *   - Each balloon is pushed exactly once and popped
 *     at most once, ensuring linear time complexity.
 *
 * Implementation Notes:
 *   - Use long double for radius calculations.
 *   - Update the radius before checking the dominance
 *     condition.
 *   - Use sufficient floating-point output precision.
 *   - No sentinel is required because each radius is
 *     finalized before insertion into the stack.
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
    vector<ll> cords;
    vector<ld> rads;
    for(ll i = 0; i < n; i++){
        ll x, r; cin >> x >> r;
        cords.push_back(x);
        rads.push_back(r);
    }

    stack<ll> st;
    for(ll i = 0; i < n; i++){
        while(!st.empty()){
            ll j = st.top();

            // Geometric constraint
            ld d = cords[i] - cords[j];
            rads[i] = min(r[i], d * d / (4.0L * rads[j]));

            // Dominance Property
            if(rads[i]>= rads[j]) st.pop();
            else break;
        }        
        st.push(i);
    }
    cout << fixed << setprecision(3);
    for(ll i = 0; i < n; i++) cout << rads[i] << "\n";
}