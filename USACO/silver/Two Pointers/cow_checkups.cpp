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
 * ------------------------------------------------------------
 * Problem: Cow Checkups
 * Source: USACO
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=1470
 * Difficulty: Silver
 *
 * Topics:
 *   - Contribution Technique
 *   - Binary Search
 *   - Prefix Sum
 *   - Sorting
 *   - Grouping by Value / Species
 *
 * Approach:
 *   Consider the contribution of each original position i.
 *
 *   Case 1: a[i] == b[i] and the reversed interval does NOT
 *   contain i.
 *
 *   The cow remains at position i, so count all intervals
 *   completely to the left or right of i:
 *
 *       left  = i * (i + 1) / 2
 *       right = (n - i - 1) * (n - i) / 2
 *
 *   Case 2: The reversed interval contains i.
 *
 *   If the cow originally at i moves to position j, we need:
 *
 *       a[i] == b[j]
 *
 *   For a fixed pair (i, j), valid reversed intervals expand
 *   symmetrically around them. The number of such intervals is:
 *
 *       min(dis[i], dis[j])
 *
 *   where:
 *
 *       dis[k] = min(k + 1, n - k)
 *
 *   For every species s, store all dis[j] where b[j] == s.
 *   Sort these distances and build prefix sums.
 *
 *   For each i, let:
 *
 *       D = dis[i]
 *       s = a[i]
 *
 *   We need:
 *
 *       sum_j min(D, dis[j])
 *
 *   over all j such that b[j] == s.
 *
 *   Binary search splits the sorted distances into:
 *
 *       dis[j] < D   -> contribute dis[j]
 *       dis[j] >= D  -> contribute D
 *
 *   The first group is queried using prefix sums, while the
 *   second contributes:
 *
 *       count * D
 *
 * Complexity:
 *   Time:  O(N log N)
 *   Space: O(N)
 * ------------------------------------------------------------
 */
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n; cin >> n;
    vector<ll>a(n), b(n);
    for(auto &x : a)cin >> x;
    for(auto &x : b)cin >> x;
    // N max = 5*10^5 -> only NlogN or N
    // Split the problems into 2 different cases (~Divide Omega to only 2 cases)
    // Through the lens of contribution of each position i
    // 1st: a[i] = b[i] (not contain the center i) 
    // -> for every i-1 to 0 or i + 1 to n - 1, choose 2 from each interval 
    // -> zC2 + z (can choose l = r) (z: length of each interval)

    // 2nd: a[i] != b[i] or a[i] = b[i] (this time, the intervals contain the center at i ~ symmetric interval) 
    //-> the position i contributes only if it can be moved to b[j] in which a[i] = b[j]
    // Observe: all valid segment [i, j], [i-1, j + 1],.., [l, r] -> as long as i + j = l + r
    // -> Suppose i < j -> care about which reach endpoints first (i -> 0 or j -> n-1) -> ans += min(dist)
    ll ans = 0;
    //Handling 1st case a[i] = b[i]
    for(ll i = 0; i < n; i++){
        if(a[i] == b[i]){
            ans += 1LL * (i) * (i+1) / 2; // i - 1 to 0
            ans += 1LL * (n-i) * (n-i-1) / 2; // i + 1 to n-1
        }
    }
    // Handing 2nd case. If we check each pair(i, j) -> O n^2 -> TLE
    // for all j in which a[i] = b[j], each j contribute min(j + 1, n - j) to ans
    // -> reframe the perspective -> if species of a[i] = s -> only care about b[j] = s

    // use a vector to store the min distance of each position to endpoints
    vector<ll>dis(n);
    for(ll i = 0; i < n; i++)dis[i] = min(i + 1, n - i);

    // use a 2D vector for query if a[i] = species s -> d[s]
    // store all the min distance of corresponding species in b
    vector<vector<ll>>d(n + 1);
    for(ll i = 0; i < n; i++){
        d[b[i]].push_back(dis[i]); // all species s (b[i]) min distance are stored in a vector
    }

    // Important: Binary Search + Prefix Sum
    // Suppose that a[i] = cur (current species). In d[cur], considering a distance D
    // if D >= d[i], only contribute d[i]
    // if D < d[i], only contribute D
    // sort the array to count the number of element >= D (binary search), and the leftovers (< D) can be queried using prefixsum (all element < D)
    for(ll i = 1; i <= n; i++){
        sort(d[i].begin(), d[i].end()); // not O n^2 because for each i, the size of d[i] is a constant c
        // all sizes add up to n -> Time Complexity: c1 logc1 + c2logc2 +.. + cnlogcn <= NlogN
    }
    vector<vector<ll>> prefix(n + 1);
    for(ll i = 1; i <= n; i++){
        prefix[i].resize(d[i].size() + 1, 0); // handle each species to achieve O(n) memory and time complexity
        // if using prefix(n+1, vector<ll>(n+1)) -> n^2 memory -> 25 * 10 ^ 10 -> cannot allocate sufficient memory
    }
    for(ll i = 1; i <= n; i++){
        for(ll j = 0; j < (ll)d[i].size(); j++)prefix[i][j + 1] = prefix[i][j] + d[i][j];
        // not O n^2 here because n (outer loop) + c1 + c2 + ... + cn (inner loop) = 2 * n
        // because the total size of all d[i] adding together equals n
    }
    for(ll i = 0; i < n; i++){
        ll cur = a[i]; // current species
        ll D = dis[i];
        auto it = lower_bound(d[cur].begin(), d[cur].end(), D);
        if(it == d[cur].begin()){ //handling edge case when all elements >= D
            ans += D * (ll)d[cur].size(); 
        }        
        // Current prefix sum return value from index 0 to pos - 1
        // For example: prefix[cur][1] = d[cur][0], prefix[cur][2] = d[cur][0] + d[cur][1],..
        // -> pos means the last (largest ~ last true) value's index < D when calling prefix[cur][pos]
        else if(it == d[cur].end()){ // edge case when all element < D
            ll pos = it - d[cur].begin();
            ans += prefix[cur][pos] - prefix[cur][0];
        }
        else{
            ll pos = it - d[cur].begin();
            ans += prefix[cur][pos] - prefix[cur][0]; // prefix[pos] means the last element < D
            ans += ((ll)d[cur].size() - 1 - pos + 1) * D; // number of elements from it to size - 1 (each contributes D) 
        }
    }
    cout << ans;
}
