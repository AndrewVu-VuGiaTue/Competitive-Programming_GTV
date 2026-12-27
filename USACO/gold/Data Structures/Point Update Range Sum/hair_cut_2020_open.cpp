#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using lli = long long int;
using ld = long double;
const ll MOD = 998244353;
const ll INF = 3e17;
using int128 = __int128;
using ull = unsigned long long;
using pll = pair<ll,ll>;
mt19937_64 randomized(chrono::steady_clock::now().time_since_epoch().count());
uniform_int_distribution<ll>dst(1, MOD - 1);
const ll MAX_N = 1e6 + 5;
const ll six = 1e6;
/*
 * Problem: Haircut
 * Contest: USACO 2020 US Open - Gold
 * Problem: 1
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=1041
 *
 * Topics:
 *   - Fenwick Tree (Binary Indexed Tree - BIT)
 *   - Inversion Counting
 *   - Frequency Counting
 *   - Contribution Technique
 *   - Threshold Analysis
 *   - Prefix Sum
 *
 * Key Observations:
 *   - Applying a haircut threshold j transforms each element:
 *       B[i] = min(A[i], j)
 *
 *   - Applying a threshold cannot create new inversions.
 *     It can only preserve or eliminate existing inversions.
 *
 *   - An original inversion (u, v), where u < v and A[u] > A[v],
 *     survives if and only if:
 *       A[v] < j
 *
 *   - Therefore, each inversion can be classified according
 *     to its smaller element rather than recalculated for
 *     every threshold.
 *
 * Contribution Definition:
 *   cnt[x] = number of original inversions whose smaller
 *            element equals x.
 *
 *   For a given threshold j:
 *       ans[j] = sum(cnt[x]) for 0 <= x < j
 *
 *   Consequently:
 *       ans[0] = 0
 *       ans[j + 1] = ans[j] + cnt[j]
 *
 * Approach:
 *   1. Maintain a frequency Fenwick Tree over the value domain.
 *
 *   2. Traverse the original array from left to right.
 *
 *   3. For each element A[i]:
 *        - Convert its value into a 1-indexed BIT coordinate:
 *            rank = A[i] + 1
 *
 *        - Count previously processed elements strictly greater
 *          than the current element:
 *            greater = i - prefix(rank)
 *          where i is the zero-indexed array position.
 *
 *        - Accumulate its inversion contribution:
 *            cnt[A[i]] += greater
 *
 *        - Update the frequency Fenwick Tree:
 *            update(rank, 1)
 *
 *   4. Compute a running prefix sum over cnt[] to answer
 *      every haircut threshold from 0 to N - 1.
 *
 * Implementation Notes:
 *   - Coordinate compression is unnecessary because all
 *     input values already belong to [0, N].
 *
 *   - Shift each value by 1 because the Fenwick Tree
 *     operates on 1-indexed coordinates.
 *
 *   - The Fenwick Tree must support indices from 1 to N + 1.
 *
 *   - Query before update ensures that only previously
 *     processed elements contribute to inversion counting.
 *
 *   - Equal values are excluded from inversion contributions.
 *
 *   - Output the running answer before adding cnt[j],
 *     because threshold j only preserves inversions whose
 *     smaller element is strictly less than j.
 *
 *   - No actual array transformations or Fenwick Tree
 *     updates are required when changing the threshold.
 *
 *   - Use long long because the number of inversions
 *     can exceed the range of a 32-bit integer.
 *
 * Complexity:
 *   - Fenwick Tree Initialization: O(N)
 *   - Inversion Counting: O(N log N)
 *   - Contribution Aggregation: O(N)
 *   - Total Time: O(N log N)
 *   - Space: O(N)
 */

// Fenwick Tree
struct Fenwick{
    ll n; 
    vector<ll> tree;
    Fenwick (ll n) : n(n), tree(n + 1, 0){};

    // Update: log N
    void update(ll i, ll val){
        for(; i <= n; i += i & -i) tree[i] += val;
    }

    // Prefix Sum: log N
    ll prefix(ll i){
        ll res = 0;
        for(; i > 0; i -= i & -i) res += tree[i];
        return res;
    }

    // Query: log N
    ll query(ll l, ll r){
        return prefix(r) - prefix(l - 1);
    }
};
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("haircut.in", "r", stdin);
    freopen("haircut.out", "w", stdout);
    ll n; cin >> n;
    vector<ll> a(n);
    for(auto &x : a) cin >> x;

    // Observation: Initially, supposing that there is an inversion a[u] > a[v], u < v
    // When we set a threshold j, this inversion does not create a new one. It only goes away
    // -> min(a[u], j) > min(a[v], j) -> a[u] > a[v] and j > a[v]
    
    // Observation: Change perspective to the contribution of each threshold
    // Defint cnt[x] as the number of inversion whose smaller element equals = x
    // When setting a threshold j -> the contribution from 0 -> j -1 is retained
    // ans[j] = sum(cnt[i]) from 0 to j - 1 ~ number of inversions whose smaller element < j
    vector<ll> cnt(n + 1, 0);

    // Fenwick Tree (based on rank) to count inversion
    Fenwick fw(n + 1); // as the fenwick tree operates with 1-index -> offset +1 to a[i]
    for(ll i = 0; i < n; i++){
        ll rank = a[i] + 1;

        // Number of previous elements greater than a[i]
        ll greater = i - fw.prefix(rank);
        cnt[a[i]] += greater; // update to cnt
        
        // update current element into Fenwick
        fw.update(rank, 1);
    }
    ll ans = 0;
    for(ll i = 0; i < n; i++){
        cout << ans << "\n"; // query first, update after as threshold j only retains inversions such that smaller element < j 
        ans += cnt[i];
    }
}

