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
 * Problem   : Painting the Barn
 * Platform  : USACO
 * Contest   : USACO 2019 February
 * Division  : Silver
 * Problem   : 2
 * Problem ID: 919
 *
 * URL:
 * https://usaco.org/index.php?page=viewproblem2&cpid=919
 *
 * Topics:
 * - 2D Difference Array
 * - 2D Prefix Sum
 * - Inclusion-Exclusion Principle
 * - Rectangle Range Updates
 * - Coordinate Geometry
 *
 * Approach:
 * 1. Represent the barn as a 2D grid of unit squares.
 * 2. Each painting operation increases the coat count
 *    of all cells in the rectangle:
 *       [x1, x2) x [y1, y2)
 *
 * 3. Use a 2D difference array to update each rectangle
 *    in O(1) using four corners:
 *       diff[x1][y1] += 1
 *       diff[x2][y1] -= 1
 *       diff[x1][y2] -= 1
 *       diff[x2][y2] += 1
 *
 * 4. Reconstruct the number of coats on each cell using
 *    a 2D prefix sum (in-place).
 *
 * 5. Count the cells with exactly K coats of paint.
 *    Each cell represents one unit of area.
 *
 * Key Insights:
 * - Rectangle coordinates describe geometric boundaries,
 *   not inclusive indices of painted cells.
 * - The upper bounds x2 and y2 are exclusive.
 * - Four-corner updates use inclusion-exclusion to
 *   cancel changes outside the target rectangle.
 * - 2D prefix sums reconstruct all rectangle updates
 *   efficiently after processing the input.
 *
 * 2D Difference Update:
 *   D[x1][y1] += 1
 *   D[x2][y1] -= 1
 *   D[x1][y2] -= 1
 *   D[x2][y2] += 1
 *
 * 2D Prefix Reconstruction:
 *   A[i][j] = D[i][j] + A[i-1][j] + A[i][j-1]
 *           - A[i-1][j-1]
 *
 * Complexity:
 * Let C = 1000 (maximum coordinate).
 *
 * Time  : O(N + C^2)
 * Space : O(C^2)
 *
 * Language : C++17
 * Status   : Solved
 * ============================================================
 */
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("paintbarn.in", "r", stdin); freopen("paintbarn.out", "w", stdout);
    ll n, k; cin >> n >> k;
    // Prefix Sum of Difference Array -> Original Array
    vector<vector<ll>> diff(1005 , vector<ll>(1005, 0)); //Many queries on 2D grid, updating the [L, R] -> Difference Array
    //Differentiate between coloring on coordinates v/s actual squares colored
    //For example, the coordinates form (1, 1) -> (3, 3) coveres 4 squares
    for(ll i = 0; i < n; i++){
        ll x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;
        diff[x1][y1]++; diff[x2][y2]++; // x2, y2 here follow inclusion/exclusion counting
        // x2, y2 mean the square [x2][y2] is not colored (different between coordinates of square grid and normal coordinates x, y)
        // they also make up for 2 times minus of diff[x1][y2] and diff[x2][y1]
        diff[x1][y2]--; diff[x2][y1]--; // ensure not overcoloring for x >= x2, y >= y2
    }
    ll ans = 0;
    // the max coordinates is 1000 for both x, y -> safe to brute force all (10^6)
    for(ll i = 0; i <= 1000; i++){
        for(ll j = 0; j <= 1000; j++){
            // Prefix sum ~ update on the fly with current i, j
            if(i > 0)diff[i][j] += diff[i-1][j];
            if(j > 0)diff[i][j] += diff[i][j-1];
            if(i > 0 && j > 0)diff[i][j] -= diff[i-1][j-1]; // minus the overcount part
            ans += diff[i][j] == k; // if square (i, j) has exactly k coats of paint
        }
    }
    cout << ans;
}
