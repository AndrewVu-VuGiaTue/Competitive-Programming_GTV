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
 * Problem: Mex Min
 * Contest: AtCoder Beginner Contest 194
 * Problem ID: ABC194 E
 * Link: https://atcoder.jp/contests/abc194/tasks/abc194_e
 *
 * Version 2: Last Occurrence + Gap Tracking
 *
 * Topics:
 *   - Minimum Excluded Value (MEX)
 *   - Perspective Transformation
 *   - Last Occurrence Array
 *   - Occurrence Gap Tracking
 *   - Sentinel Technique
 *   - Online Processing
 *   - Bounded Value Domain
 *
 * Key Observations:
 *   - Instead of fixing a window and calculating its MEX,
 *     fix a value x and determine whether there exists
 *     a window of length M that does not contain x.
 *   - The minimum MEX among all windows is equivalent to
 *     the smallest value absent from at least one window.
 *   - A value x is a feasible candidate if and only if
 *     there exists a contiguous gap of length >= M
 *     containing no occurrence of x.
 *
 * Data Structures:
 *   - last_seen[x]: most recent processed occurrence of x.
 *   - valid[x]: whether there exists at least one window
 *     of length M that does not contain x.
 *
 * Gap Classification:
 *   - Prefix Gap:
 *       Number of positions before the first occurrence.
 *
 *   - Internal Gap:
 *       Number of positions between two consecutive
 *       occurrences of the same value.
 *
 *   - Suffix Gap:
 *       Number of positions after the last occurrence.
 *
 * Approach:
 *   - Initialize last_seen[x] = -1 for every value x.
 *   - Initialize valid[x] = false.
 *   - Traverse the array from left to right.
 *   - For each current value cur = a[i]:
 *
 *       gap = i - last_seen[cur] - 1
 *
 *     If gap >= M, mark valid[cur] = true.
 *   - Update last_seen[cur] = i after checking the gap.
 *   - After the traversal, check the suffix gap
 *     for every value x in [0, N]:
 *
 *       gap = N - last_seen[x] - 1
 *
 *     If gap >= M, mark valid[x] = true.
 *   - Traverse valid[] from 0 to N and return
 *     the first value marked as true.
 *
 * Sentinel Technique:
 *   - Use -1 as the virtual left boundary.
 *   - Use N as the virtual right boundary.
 *   - For a value with occurrences p1, p2, ..., pk,
 *     consider the augmented sequence:
 *
 *       -1, p1, p2, ..., pk, N
 *
 *   - Every gap can be calculated uniformly as:
 *
 *       gap = next_position - previous_position - 1
 *
 *   - This naturally handles values appearing zero,
 *     one, or multiple times without separate cases.
 *   - If a value never appears, last_seen[x] remains -1,
 *     resulting in a suffix gap of length N.
 *
 * Correctness:
 *   - A gap of length >= M guarantees the existence
 *     of a window of length M that excludes x.
 *   - Checking prefix, internal, and suffix gaps covers
 *     every possible interval not containing x.
 *   - The smallest feasible missing value is therefore
 *     the minimum MEX among all possible windows.
 *
 * Implementation Notes:
 *   - Update last_seen online, not through precomputation.
 *   - Calculate the gap before updating last_seen[cur].
 *   - Subtract 1 to exclude both occurrence boundaries.
 *   - Allocate arrays of size N + 1 because MEX may equal N.
 *   - valid[x] indicates absence from some window,
 *     not necessarily that x is the MEX of that window.
 *
 * Optimization over Version 1:
 *   - Transforms window-based processing into
 *     value-based feasibility checking.
 *   - Eliminates the ordered set and frequency array.
 *   - Replaces logarithmic set operations with
 *     constant-time array accesses.
 *   - Improves time complexity from O(N log N)
 *     to optimal O(N).
 *
 * Time Complexity: O(N)
 * Space Complexity: O(N)
 */



int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m; cin >> n >> m;
    vector<ll> a(n);
    for(auto &x : a) cin >> x; 

    // Observation: Switching from interval to a single value
    // A value not appearing a window could be the mex of that window
    // Using constraint 0 <= a[i] < n -> create an array "valid" to mark all could-be-mex value
    vector<bool> valid(n + 1, false);

    // A value not appearing in an array could be a mex. 
    // For a value with appearance >= 1 in the array. Use a last position array to check the condition
    // last position means the position having the same value closest to the position of the current value
    
    // Supposing that the value of the two are the same
    // If i - last_seen - 1 >= m -> a valid mex (prefix + internal check)
    // n - last_seen - 1>= m (suffix check + values never existing) for the value appearing at most 1 or 0
    // The inequality must have -1. If i - last_seen = m. For example, m = 3, last_seen = 2, i = 5
    // The will be a window covering [2, 3, 4] and another covering [3, 4, 5] -> the value still can appear in all the windows
    vector<ll> last_seen(n + 1, -1);

    // Prefix + Internal gap check
    for(ll i = 0; i < n; i++){
        ll gap = i - last_seen[a[i]] - 1;
        if(gap >= m) valid[a[i]] = true;
        last_seen[a[i]] = i;
    }

    // Suffix gap + never appear check 
    // Now last_seen has carried the final position of a value 
    for(ll x = 0; x <= n; x++){
        ll gap = n - last_seen[x] - 1;
        if(gap >= m) valid[x] = true;
    }

    for(ll i = 0; i <= n; i++){
        if(valid[i]){
            cout << i;
            return 0;
        }
    }
}

