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
 * Problem: Swapity Swap
 * Contest: USACO 2020 February - Bronze, Problem 3
 * Link: https://usaco.org/index.php?page=viewproblem2&cpid=1013
 *
 * Topics:
 *   - Graph Theory
 *   - Functional Graph
 *   - Permutation Cycle Decomposition
 *   - Simulation / Modular Arithmetic
 *
 * Approach:
 *   1. Simulate both reversals once to construct a permutation.
 *   2. Represent each position as a node with one outgoing edge.
 *   3. Since in-degree = out-degree = 1 for every node,
 *      each connected component forms a directed cycle.
 *   4. Traverse each cycle using a visited array.
 *   5. Rotate each cycle by K % cycle_size to determine
 *      the final arrangement after K transformations.
 *
 * Complexity:
 *   Time:  O(N)
 *   Space: O(N)
 */

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("swap.in", "r", stdin);
    freopen("swap.out", "w", stdout);
    ll n, k; cin >> n >> k;
    vector<ll>cow(n + 1);
    for(ll i = 1; i <= n; i++)cow[i] = i; //Initial Position of each cow
    ll a1, a2, b1, b2; cin >> a1 >> a2 >> b1 >> b2;
    auto simulate = [&](ll a1, ll a2){
        ll l = a1, r = a2;
        while(l < r){
            swap(cow[l], cow[r]);
            l++; r--;
        }
    };
    simulate(a1, a2); simulate(b1, b2); //After 2 times simulate
    vector<bool>visited(n + 1, false);
    vector<ll> ans(n + 1);
    for(ll i = 1; i <= n; i++){
        if(visited[i])continue;
        ll u = i;
        vector<ll>cycle;
        // detect cycle with this simple version (without Floyd's Turtoise for functional graph)
        // as the each node in the graph has in_deg = 1 and out_deg = 1, ensuring each CC is a cycle
        do{
            cycle.push_back(u); visited[u] = true;
            u = cow[u];
        }while(u != i);
        for(ll j = 0; j < (ll)cycle.size(); j++){
            ans[cycle[j]] = cycle[(j + k) % (ll)cycle.size()];
        }
    }
    for(ll i = 1; i <= n; i++)cout << ans[i] << "\n";
}
