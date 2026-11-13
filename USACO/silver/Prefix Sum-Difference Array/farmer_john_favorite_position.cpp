#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 998244353;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;

/*
 * ============================================================
 * Problem   : Farmer John's Favorite Operation
 * Platform  : USACO
 * Contest   : USACO 2025 January
 * Division  : Silver
 * Problem   : 2
 * Problem ID: 1471
 *
 * URL:
 * https://usaco.org/index.php?page=viewproblem2&cpid=1471
 *
 * Topics:
 * - Modular Arithmetic
 * - Circular Array / Array Doubling
 * - Sorting
 * - Median / Absolute Distance Minimization
 * - Sliding Window
 * - Prefix Sum
 *
 * Approach:
 * 1. Reduce each a[i] modulo M.
 * 2. Sort the residues in ascending order.
 * 3. Duplicate the array, adding M to the second half.
 * 4. Enumerate all windows of length N.
 * 5. For each window, choose its median as the optimal
 *    target for minimizing the sum of absolute distances.
 * 6. Use prefix sums to calculate each window's cost
 *    in O(1), and take the minimum over all windows.
 *
 * Key Insight:
 * - We want all elements to have the same remainder mod M.
 * - Modular distance is the shortest distance on a circle.
 * - Unwrapping the circle converts the problem into
 *   minimizing the sum of absolute distances on a line.
 * - The median minimizes that sum.
 *
 * Complexity:
 * Time  : O(N log N)
 * Space : O(N)
 *
 * Language : C++17
 * Status   : Solved
 * ============================================================
 */
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll t; cin >> t;
    while(t--){
        // 2 layers of problems:
        // Layer 1: find x for minimum operation required (Bessie can choose any x)
        // Layer 2: for fixed x, find minimum operation to ensure every (a[i] - x) % m = 0
        ll n, m; cin >> n >> m;
        vector<ll>a(n);
        for(auto &x : a)cin >> x;
        // Target: Find x to minimize sum of abs(x - ai) -> median
        // This is different between 1-D array and Modulo array -> use circular modulo array and use median of this array
        for(auto &x : a) x %= m; //transform ai into modulo (only considering the modulo property)
        sort(a.begin(), a.end()); // ensure the increasing order of circular modulo array
        vector<ll>b(2 * n); // duplicate first n modulo of a and next n modulo of +m modulo
        for(ll i = 0; i < n; i++)b[i] = a[i];
        for(ll i = n; i < 2*n; i++)b[i] = a[i-n] + m;
        // prefix sum on circular modulo array
        vector<ll>prefix(2 * n + 1, 0);
        for(ll i = 1; i <= 2 * n; i++)prefix[i] = (prefix[i-1] + b[i-1]);
        ll ans = INF;
        for(ll l = 0; l < n; l++){
            //every window of length n
            ll r = l + n - 1;
            ll mid = (l + r)/2;;
            ll L = b[mid] * (mid - l) - (prefix[mid] - prefix[l]);
            ll R =  (prefix[r + 1] - prefix[mid + 1]) - b[mid] * (r - mid);
            ans = min(ans, L + R);
        }   
        cout << ans << "\n";
    }
}
