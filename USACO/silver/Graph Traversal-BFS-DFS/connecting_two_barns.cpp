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
Problem: Connecting Two Barns (https://usaco.org/index.php?page=viewproblem2&cpid=1159)
Platform: USACO
Level: Silver
Topic: Connected Components, Binary Search
Complexity: O(N log N + M)

Key idea:
Compress graph into connected components.
Try C1 -> C -> CN for every component C.
*/
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll t; cin >> t;
    while(t--){
        ll n, m; cin >> n >> m;
        vector<vector<ll>>adj(n);
        for(ll i = 1; i <= m; i++){
            ll u, v; cin >> u >> v; u--; v--;
            adj[u].push_back(v); adj[v].push_back(u);
        }
        //store the CC_id of each node
        vector<ll>comp_id(n);
        vector<vector<ll>> comp(n); // maximum n CC in a graph n vertices
        vector<bool>visited(n, false);
        ll id = 0;
        for(ll i = 0; i < n; i++){
            if(visited[i])continue;
            queue<ll>q; q.push(i); visited[i] = true;
            while(!q.empty()){
                auto u = q.front(); q.pop();
                comp_id[u] = id; comp[id].push_back(u);
                for(auto v : adj[u]){
                    if(visited[v])continue;
                    q.push(v); visited[v] = true;
                }
            }
            id++;
        }
        ll id1 = comp_id[0], idn = comp_id[n-1];
        sort(comp[id1].begin(), comp[id1].end()); sort(comp[idn].begin(), comp[idn].end()); // we only need to use the CC of 1 and n for Binary Search
        // Because of the maximum 2 path, we can only build 1 -> c -> n or directly 1 -> n, c is a CC. We need to consider each node in c
        vector<ll>dist1(n, INF), distN(n, INF);
        // Calculate cost with lower_bound
        auto cost = [&](ll x, ll id){
            auto it1 = lower_bound(comp[id].begin(), comp[id].end(), x);
            ll mn = INF;
            if(it1 != comp[id].end())mn = min(mn, abs(*it1 - x));
            if(it1 != comp[id].begin())mn = min(mn, abs(*(it1 - 1) - x));
            return mn;
        };
        // N log N
        for(ll i = 0; i < n; i++){
            ll id_cur = comp_id[i]; //find shortest path from CC1 to CC_C (current id) and to CCN
            ll d1 = cost(i, id1), d2 = cost(i, idn);
            dist1[id_cur] = min(dist1[id_cur], d1 * d1); //shortest path from cc1 to cc_curid 
            distN[id_cur] = min(distN[id_cur], d2 * d2); // shortest path from cc_curid to ccn
        }
        ll ans = INF;
        for(ll i = 0; i < id; i++){
            ans = min(ans, dist1[i] + distN[i]); //min cost from CC1 to CCi to CCN
        }
        cout << ans << "\n";
    }
}
