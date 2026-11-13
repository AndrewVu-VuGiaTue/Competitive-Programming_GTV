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
 * Problem   : The Lazy Cow
 * Platform  : USACO
 * Contest   : USACO 2014 March
 * Division  : Silver
 * Problem   : 2
 * Problem ID: 416
 *
 * URL:
 * https://usaco.org/index.php?page=viewproblem2&cpid=416
 *
 * Topics:
 * - 2D Prefix Sum
 * - Manhattan Distance
 * - Coordinate Transformation (45-degree Rotation)
 * - Rectangle Sum Query
 * - Brute Force / Complete Search
 *
 * Approach:
 * 1. Enumerate every possible starting position for Bessie.
 * 2. Bessie can reach any cell satisfying:
 *       |r - r0| + |c - c0| <= K
 *    This forms a diamond-shaped region.
 *
 * 3. Transform coordinates:
 *       u = r + c
 *       v = r - c + N
 *
 *    The diamond becomes an axis-aligned square:
 *       u0 - K <= u <= u0 + K
 *       v0 - K <= v <= v0 + K
 *
 * 4. Build a 2D prefix sum on the transformed grid.
 *    Nonexistent cells contribute zero.
 *
 * 5. For each valid Bessie's position:
 *    - Calculate its transformed coordinates.
 *    - Determine the rectangle boundaries.
 *    - Clamp boundaries to the grid.
 *    - Query the total grass using 2D prefix sums.
 *    - Update the maximum answer.
 *
 * Key Insights:
 * - Manhattan distance creates diamond-shaped regions.
 * - A 45-degree coordinate transformation converts
 *   diamonds into axis-aligned rectangles.
 * - This enables O(1) rectangle sum queries.
 * - Enumerating all starting positions takes O(N^2).
 *
 * 2D Prefix Sum Formula (0-indexed grid):
 *   P[i+1][j+1] = P[i][j+1] + P[i+1][j]
 *               - P[i][j] + grid[i][j]
 *
 * Rectangle Query (inclusive boundaries):
 *   sum = P[r2+1][c2+1]
 *       - P[r1][c2+1]
 *       - P[r2+1][c1]
 *       + P[r1][c1]
 *
 * Complexity:
 * Time  : O(N^2)
 * Space : O(N^2)
 *
 * Language : C++17
 * Status   : Solved
 * ============================================================
 */
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("lazy.in", "r", stdin);
    freopen("lazy.out", "w", stdout);
    ll n, k; cin >> n >> k;
    // Normally, Bessie goes in a diamond (rhombus) shape ~ Manhattan Distance |dx| + |dy| <= k
    vector<vector<ll>>a(2 * n, vector<ll>(2*n, -1)); // Vector for 45-deg rotation -> convert into rectangular/square for prefix sum 2D
    // Nonexistent values = -1 -> not affecting prefix sum 
    for(ll i = 0; i < n; i++){
        for(ll j = 0; j < n; j++)cin >> a[i + j][i - j + n]; //transform 45-deg
    }
    ll ans = 0;
    // prefix sum 2D initiated 
    vector<vector<ll>> prefix(2 * n + 1, vector<ll>(2 * n + 1, 0));
    for(ll i = 0; i < 2*n; i++){
        for(ll j = 0; j < 2 * n; j++){
            ll val = max(0LL, a[i][j]); // Ensure nonexistent value does not affect prefix sun 
            prefix[i+1][j+1] = (prefix[i][j+1] + prefix[i+1][j] - prefix[i][j]) + val;
        }
    }
    // Start query + Brute force on each position
    for(ll i = 0; i < 2 * n; i++){
        for(ll j = 0; j < 2 * n; j++){
            if(a[i][j] == -1)continue; // nonexistent value -> skip
            ll upper_row = max(i - k, 0LL), lower_row = min(i + k, 2 * n-1); // check valid row after transforming
            ll upper_col = max(j - k, 0LL), lower_col = min(j + k, 2 * n -1); // check valid col after transforming
            ans = max(ans, prefix[lower_row + 1][lower_col + 1] - prefix[lower_row+1][upper_col] - prefix[upper_row][lower_col+1] + prefix[upper_row][upper_col]);
        }
    }
    cout << ans;
}